struct Forwarder {
 void Inner(long first,long second);
 Forwarder *Forward(long first,long second);
};
Forwarder *Forwarder::Forward(long first,long second)
{
 Inner(first,second);
 return this;
}
