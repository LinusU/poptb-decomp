struct WordPair{unsigned short first;unsigned short second;};
unsigned char MatchWordPairHighBits(WordPair *first,WordPair *second)
{
 return (short)((second->first^first->first)&0xfe00)==0&&(short)((second->second^first->second)&0xfe00)==0;
}
