#include <string.h>
struct StringObject {
 void InvokeStringOperation(long value,long mode,const char *text,long length);
 void MeasureAndInvokeString(long value,const char *text);
};
void StringObject::MeasureAndInvokeString(long value,const char *text)
{
 InvokeStringOperation(value,1,text,strlen(text));
}
