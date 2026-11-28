#include "catalog.h"
#include "query.h"

#include <cstdlib>
#include <cstring>
#include <vector>

const Status ScanSelect(const string &result, int projCnt,
                        const AttrDesc projNames[], const AttrDesc *attrDesc,
                        Operator op, const char *filter, int reclen);

const Status QU_Select(const string &result, int projCnt,
                       const attrInfo projNames[], const attrInfo *attr,
                       Operator op, const char *attrValue)
{
    cout << "Doing QU_Select " << endl;
    if (projCnt <= 0 || projNames == NULL || result.empty())
        return BADSCANPARM;

    vector<AttrDesc> projection(projCnt);
    int reclen = 0;
    for (int i = 0; i < projCnt; ++i) {
        Status status = attrCat->getInfo(projNames[i].relName,
                                         projNames[i].attrName, projection[i]);
        if (status != OK)
            return status;
        reclen += projection[i].attrLen;
    }

    if (attr == NULL)
        return ScanSelect(result, projCnt, &projection[0], NULL, op, NULL, reclen);
    if (attrValue == NULL)
        return BADSCANPARM;

    AttrDesc predicate;
    Status status = attrCat->getInfo(attr->relName, attr->attrName, predicate);
    if (status != OK)
        return status;
    if (attr->attrType != -1 && attr->attrType != predicate.attrType &&
        !(attr->attrType == INTEGER && predicate.attrType == FLOAT))
        return ATTRTYPEMISMATCH;

    // startScan keeps the filter pointer until ScanSelect finishes.
    int intValue;
    float floatValue;
    const char *filter = attrValue;
    switch (predicate.attrType) {
    case INTEGER:
        intValue = std::atoi(attrValue);
        filter = reinterpret_cast<const char *>(&intValue);
        break;
    case FLOAT:
        floatValue = static_cast<float>(std::atof(attrValue));
        filter = reinterpret_cast<const char *>(&floatValue);
        break;
    case STRING:
        break;
    default:
        return BADSCANPARM;
    }
    return ScanSelect(result, projCnt, &projection[0], &predicate, op, filter, reclen);
}

const Status ScanSelect(const string &result, int projCnt,
                        const AttrDesc projNames[], const AttrDesc *attrDesc,
                        Operator op, const char *filter, int reclen)
{
    cout << "Doing HeapFileScan Selection using ScanSelect()" << endl;
    Status status;
    HeapFileScan input(projNames[0].relName, status);
    if (status != OK)
        return status;
    if (attrDesc == NULL)
        status = input.startScan(0, 0, STRING, NULL, EQ);
    else
        status = input.startScan(attrDesc->attrOffset, attrDesc->attrLen,
                                 static_cast<Datatype>(attrDesc->attrType), filter, op,
                                 attrDesc->attrType == STRING ? std::strlen(filter) : 0);
    if (status != OK)
        return status;

    InsertFileScan output(result, status);
    if (status != OK)
        return status;

    vector<char> tuple(reclen);
    Record projected = { &tuple[0], reclen };
    const bool sameRelation = (result == projNames[0].relName);
    vector<char> deferred;
    RID inputRid, outputRid;
    while ((status = input.scanNext(inputRid)) == OK) {
        Record record;
        status = input.getRecord(record);
        if (status != OK)
            return status;

        const char *data = static_cast<const char *>(record.data);
        int offset = 0;
        for (int i = 0; i < projCnt; ++i) {
            const AttrDesc &column = projNames[i];
            if (column.attrOffset + column.attrLen > record.length)
                return INVALIDRECLEN;
            std::memcpy(&tuple[offset], data + column.attrOffset, column.attrLen);
            offset += column.attrLen;
        }

        // An insert into the source would make new rows visible to this scan.
        if (sameRelation)
            deferred.insert(deferred.end(), tuple.begin(), tuple.end());
        else {
            status = output.insertRecord(projected, outputRid);
            if (status != OK)
                return status;
        }
    }
    if (status != FILEEOF)
        return status;
    status = input.endScan();
    if (status != OK)
        return status;

    for (size_t i = 0; i < deferred.size(); i += reclen) {
        projected.data = &deferred[i];
        status = output.insertRecord(projected, outputRid);
        if (status != OK)
            return status;
    }
    return OK;
}
