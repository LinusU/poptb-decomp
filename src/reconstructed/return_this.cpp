struct SmallObject {
 unsigned long value;
 SmallObject *GetObject(void);
};
SmallObject *SmallObject::GetObject(void)
{
 return this;
}
