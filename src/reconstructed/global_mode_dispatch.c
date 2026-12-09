extern unsigned long global_mode;
extern void (*mode_zero_handler)(void);
extern void (*mode_one_handler)(void);
void DispatchGlobalMode(void)
{
 switch(global_mode) {
 case 0:mode_zero_handler();break;
 case 1:mode_one_handler();break;
 }
}
