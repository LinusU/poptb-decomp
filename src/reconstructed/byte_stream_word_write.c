#pragma pack(push, 1)
typedef struct ByteStream {
    unsigned char observed_prefix[8];
    unsigned char *bytes;
    unsigned char observed_gap[8];
    unsigned long position;
} ByteStream;
#pragma pack(pop)

void WriteBigEndianWordToByteStream(ByteStream *stream,long value)
{
    stream->bytes[stream->position]=(unsigned char)(value>>8);
    stream->position++;
    stream->bytes[stream->position]=(unsigned char)value;
    stream->position++;
}
