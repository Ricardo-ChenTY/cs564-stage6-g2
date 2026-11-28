#include "catalog.h"
#include "query.h"

#include <cstdlib>
#include <cstring>
#include <set>
#include <vector>

const Status QU_Insert(const string &relation, const int attrCnt,
                       const attrInfo attrList[])
{
    RelDesc rel;
    Status status = relCat->getInfo(relation, rel);
    if (status != OK)
        return status;
    if (attrList == NULL || attrCnt != rel.attrCnt)
        return BADCATPARM;

    // Assemble the entire row before changing the heap file. The parser
    // supplies literals as text, in the order used by the INSERT statement.
    vector<char> tuple;
    set<int> seenOffsets;
    for (int i = 0; i < attrCnt; ++i) {
        const attrInfo &input = attrList[i];
        AttrDesc column;
        status = attrCat->getInfo(relation, input.attrName, column);
        if (status != OK)
            return status;
        if (!seenOffsets.insert(column.attrOffset).second)
            return DUPLATTR;
        if (input.attrValue == NULL)
            return BADCATPARM;
        if (column.attrType != input.attrType)
            return ATTRTYPEMISMATCH;

        const size_t end = column.attrOffset + column.attrLen;
        if (tuple.size() < end)
            tuple.resize(end, '\0');
        char *field = &tuple[column.attrOffset];
        const char *value = static_cast<const char *>(input.attrValue);
        switch (column.attrType) {
        case INTEGER: {
            int number = std::atoi(value);
            std::memcpy(field, &number, sizeof(number));
            break;
        }
        case FLOAT: {
            float number = static_cast<float>(std::atof(value));
            std::memcpy(field, &number, sizeof(number));
            break;
        }
        case STRING: {
            size_t length = std::strlen(value);
            if (length > static_cast<size_t>(column.attrLen))
                return ATTRTOOLONG;
            std::memcpy(field, value, length);
            break;
        }
        default:
            return ATTRTYPEMISMATCH;
        }
    }

    InsertFileScan output(relation, status);
    if (status != OK)
        return status;
    Record record = { &tuple[0], static_cast<int>(tuple.size()) };
    RID rid;
    return output.insertRecord(record, rid);
}
