typedef struct StreamState {
 unsigned long gap0[2];
 unsigned long field8;
 unsigned short fieldc;
 unsigned short pad;
 unsigned long field10;
 unsigned long gap14;
 unsigned long field18;
 unsigned long field1c;
 StreamState();
} StreamState;
StreamState::StreamState()
{
 fieldc=0;
 field10=0;
 field1c=0;
 field8=0;
 field18=0;
}
