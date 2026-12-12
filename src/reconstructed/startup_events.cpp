struct RawEvent {
    unsigned char type, source, code, modifier;
    unsigned short x, y;
    int extra;
};
struct EventQueue { int Read(int, RawEvent *); };
extern EventQueue startupQueue;
struct StartupEvent {
    unsigned char type, code;
    unsigned short modifier;
    unsigned long value;
    int source;
};

int ReadStartupEvent(StartupEvent *event)
{
    RawEvent input;
    if (!event) return 0;
    if (startupQueue.Read(1, &input)) {
        event->source = input.source;
        switch (input.type) {
        case 1:
            event->type = 1;
            event->code = input.code;
            event->modifier = input.modifier;
            event->value = 0;
            break;
        case 2:
            event->code = input.code;
            event->modifier = input.modifier;
            event->value = ((unsigned long)input.y << 16) | input.x;
            event->type = 1;
            break;
        case 3:
            event->type = 0;
            break;
        case 4:
            event->type = 0;
            break;
        case 5:
            event->modifier = *(unsigned short *)&input.code;
            event->value = *(unsigned long *)&input.y;
            event->type = 3;
            break;
        }
        return event->type;
    }
    return 0;
}
