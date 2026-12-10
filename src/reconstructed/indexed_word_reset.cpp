void ResetIndexedWord(char index)
{
 if(index!=-1)
  *(short *)(0x93a7ae+index*24)=0;
}
