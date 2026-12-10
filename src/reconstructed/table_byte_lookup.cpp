extern unsigned char image_data[];
unsigned long LookupTableByte(unsigned long index)
{
 if(index!=0x63)
  return image_data[(0x89a059-0x402000)+index*24];
 return image_data[0x89a315-0x402000];
}
