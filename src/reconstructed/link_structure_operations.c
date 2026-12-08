typedef struct LinkNodeTag LinkNode;
struct LinkNodeTag{LinkNode*next;LinkNode*previous;};
LinkNode *ValidateFirstLink(LinkNode **head)
{
    LinkNode *node=*head;
    if((unsigned long)head-(unsigned long)node+4>=1)return node;
    return 0;
}
void InitializeLinkTriple(unsigned long *object)
{
    unsigned long *second=object+1;
    object[2]=(unsigned long)object;
    object[0]=(unsigned long)second;
    second[0]=0;
}
void InsertLinkNode(unsigned long unused,volatile unsigned long *position,unsigned long *node)
{
    unsigned long next=position[0];
    node[0]=next;
    node[1]=(unsigned long)position;
    ((unsigned long *)position[0])[1]=(unsigned long)node;
    position[0]=(unsigned long)node;
}
int LinkNodePairNonzero(LinkNode **head,LinkNode *target)
{
    return head!=0&&target!=0;
}
int ChainContainsLink(LinkNode **head,LinkNode *target)
{
    LinkNode *node=*head;
    while(node->next!=0){
        if((target!=node)==0)return 1;
        node=node->next;
    }
    return 0;
}
