unsigned char TestIndexedEntry(unsigned long index)
{
 unsigned char *entry=(unsigned char *)(0x89d1c8+index*3173);
 if(entry[0xc20]!=0 && *(long *)(entry+0x949)<=0x60)
  return 0;
 return 1;
}
