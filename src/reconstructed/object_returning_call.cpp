struct ReturningObject {
 void InvokeBaseOperation();
 ReturningObject *InvokeOperation();
};
ReturningObject *ReturningObject::InvokeOperation()
{
 InvokeBaseOperation();
 return this;
}
