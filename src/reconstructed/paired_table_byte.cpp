extern unsigned char image_data[];
unsigned long LookupPairedTableByte(unsigned long index)
{
 if((image_data[0x89d17c-0x402000]&0x20)!=0)
  return image_data[index*62+(0x5a80fe-0x402000)];
 return image_data[index*62+(0x5a80fd-0x402000)];
}
