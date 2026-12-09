char __stdcall GetDriveLetter(const char *path)
{
 if(path[1]==':')return path[0];
 return 0;
}
