#include "catalog.h"
#include "query.h"

#include <cstdlib>
#include <cstring>

const Status QU_Delete(const string &relation, const string &attrName,
                       const Operator op, const Datatype type,
                       const char *attrValue)
{
    RelDesc rel;
    Status status = relCat->getInfo(relation, rel);
    if (status != OK)
        return status;

    HeapFileScan scan(relation, status);
    if (status != OK)
        return status;

    // startScan borrows the filter for the duration of the scan.
    int intValue;
    float floatValue;
    if (attrName.empty() && attrValue == NULL) {
        status = scan.startScan(0, 0, STRING, NULL, EQ);
    } else {
        if (attrName.empty() || attrValue == NULL)
            return BADSCANPARM;
        AttrDesc column;
        status = attrCat->getInfo(relation, attrName, column);
        if (status != OK)
            return status;
        if (column.attrType != type)
            return ATTRTYPEMISMATCH;

        const char *filter = attrValue;
        if (type == INTEGER) {
            intValue = std::atoi(attrValue);
            filter = reinterpret_cast<const char *>(&intValue);
        } else if (type == FLOAT) {
            floatValue = static_cast<float>(std::atof(attrValue));
            filter = reinterpret_cast<const char *>(&floatValue);
        }
        status = scan.startScan(column.attrOffset, column.attrLen, type, filter, op,
                                type == STRING ? std::strlen(filter) : 0);
    }
    if (status != OK)
        return status;

    RID rid;
    while ((status = scan.scanNext(rid)) == OK) {
        status = scan.deleteRecord();
        if (status != OK)
            return status;
    }
    if (status != FILEEOF)
        return status;
    return scan.endScan();
}
