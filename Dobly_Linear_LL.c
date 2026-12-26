#include<stdio.h>
#include<stdlib.h>

#pragma pack(1)
typedef struct node
{
    int data;
    struct node* next;
    struct node* prev;  //$
}NODE ,*PNODE,**PPNODE;

void InsertFirst(PPNODE first,int iNo)
{
    PNODE newn = NULL;
    newn = (PNODE) malloc(sizeof(NODE));
    newn->data = iNo;
    newn->next = NULL;
    newn->prev = NULL; //$

    if(*first==NULL)   //LL is empty  
    {
        *first = newn;
    }
    else    //LL contains atleast one node 
    {
        newn->next = *first;         
        (*first)->prev = newn; //$  
        *first = newn;               
    }
}

void InsertLast(PPNODE first,int iNo)
{
    PNODE newn = NULL;
    PNODE temp = NULL;
    newn = (PNODE) malloc(sizeof(NODE));
    newn->data = iNo;
    newn->next = NULL;
    newn->prev = NULL; //$

    if(*first==NULL)   //LL is empty
    {
        *first = newn;
    }
    else    //LL contains atleast one node 
    {
         temp = *first;

         while(temp->next!=NULL)
         {
            temp = temp->next;
         }

         temp->next = newn;
         newn->prev = temp;  //$  
    }
}

void DeleteFirst(PPNODE first)
{
    PNODE temp = NULL;
    if(*first==NULL)  //LL is empty
    {
        return;
    }
    else if((*first)->next==NULL) //LL Contains one node
    {
        free(*first);
        *first = NULL;
    }
    else    //LL Contains more than one node
    {
        temp = *first;                
        *first = (*first)->next;      // *first = (*first)->next;  
        (*first)->prev = NULL;    //$    //free((*first)->prev)
        free(temp);                   // (*first)->prev = NULL;
    }
}

void DeleteLast(PPNODE first)
{
    PNODE temp = NULL;
    if(*first==NULL)  //LL is empty
    {
        return;
    }
    else if((*first)->next==NULL) //LL Contains one node
    {
        free(*first);
        *first = NULL;
    }
    else    //LL Contains more than one node
    {
        temp = *first;
        while(temp->next->next!=NULL)   //while(temp->next!=NULL)
        {
            temp = temp->next;
        }

        free(temp->next);              //temp->prev->next= NULL; //$
        temp->next = NULL;              //free(temp)
    }
}

void Display(PNODE first)
{
    printf("Elements of the linked list are \n");

    printf("NULL <=> ");
    while(first!=NULL)
    {
        printf("| %d | <=> ",first->data);
        first=first->next;
    }
    printf("NULL\n");
}

int Count (PNODE first)
{
    int iCount = 0;
    while(first!=NULL)
    {
        iCount++;
        first=first->next;
    }
    return iCount;
}

void InsertAtPos(PPNODE first,int iNo,int iPos)
{
    PNODE temp = NULL;
    PNODE newn = NULL;
    int iSize = 0,i = 0;
    iSize = Count(*first);

    if((iPos<1)||(iPos>iSize+1))
    {
        printf("Invalid Position\n");
        return;
    }
    if(iPos == 1)
    {
        InsertFirst(first,iNo);
    }
    else if(iPos == iSize+1)
    {
        InsertLast(first,iNo);
    }
    else
    {
        newn = (PNODE)malloc(sizeof(NODE));
        newn->data = iNo;
        newn->next = NULL;
        newn->prev = NULL;  //$

        temp = *first;

        for(i = 1;i<iPos-1;i++) //i<=iPos-1
        {
            temp = temp->next;
        }

        //Right part
        newn->next = temp->next;  
        temp->next->prev = newn; //$

        //Left part
        temp->next=newn;
        newn->prev = temp; //$
    }
}

void DeleteAtPos(PPNODE first,int iPos)
{
    PNODE temp = NULL;
    PNODE target = NULL;
    int iSize = 0,i = 0;
    iSize = Count(*first);

    if((iPos<1)||(iPos>iSize))
    {
        printf("Invalid Position\n");
        return;
    }
    if(iPos == 1)
    {
        DeleteFirst(first);
    }
    else if(iPos == iSize)
    {
        DeleteLast(first);
    }
    else
    {
        temp = *first;

        for(i = 1;i<iPos-1;i++) //i<=iPos-1
        {
            temp = temp->next;
        }

        target = temp->next; //can do without using target

        temp->next=temp->next->next;
        temp->next->prev = temp; //$
        free(target);   
    }
}

int main()
{
    PNODE head = NULL;
    int iRet = 0;

    InsertFirst(&head,51);
    InsertFirst(&head,21);
    InsertFirst(&head,11);

    Display(head);
    iRet = Count(head);

    printf("Number of nodes are : %d\n",iRet);

    InsertLast(&head,101);
    InsertLast(&head,111);
    
    Display(head);
    iRet = Count(head);

    printf("Number of nodes are : %d\n",iRet);

    InsertAtPos(&head,105,5);

    Display(head);
    iRet = Count(head);

    printf("Number of nodes are : %d\n",iRet);

    DeleteAtPos(&head,5);

    Display(head);
    iRet = Count(head);

    printf("Number of nodes are : %d\n",iRet);

    DeleteFirst(&head);
    DeleteLast(&head);

      Display(head);
    iRet = Count(head);

    printf("Number of nodes are : %d\n",iRet);


    return EXIT_SUCCESS;
}
