extern "C" char *strcpy(char *,const char *);
extern "C" char *strcat(char *,const char *);
#pragma intrinsic(strcpy,strcat)
char *__stdcall CopyStringStdcall(char *destination,char *source)
{
    return strcpy(destination,source);
}
char *__stdcall ConcatenateStringStdcall(char *destination,char *source)
{
    return strcat(destination,source);
}
