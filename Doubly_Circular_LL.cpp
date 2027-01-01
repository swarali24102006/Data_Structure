#include<iostream>
using namespace std;

struct node
{
    int data;
    struct node* next;
    struct node* prev;
};

typedef struct node NODE;
typedef struct node* PNODE;

class DoublyCL
{
    public:
        PNODE first;
        PNODE last;
        int iCount;

        DoublyCL()
        {
            first = NULL;
            last = NULL;
            iCount = 0;
        }

        void InsertFirst(int iNo)
        {
            PNODE newn = NULL;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if((first==NULL)&&(last==NULL))
            {
                first = newn;
                last = newn;
            }
            else
            {
                newn->next = first;
                first->prev = newn;
                first = newn;
            }
            last->next = first;
            first->prev = last;
            iCount++;
        }
        void InsertLast(int iNo)
        {
            PNODE newn = NULL;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if((first==NULL)&&(last==NULL))
            {
                first = newn;
                last = newn;
            }
            else
            {
                last->next = newn;
                newn->prev = last;
                last = newn;
            }
            last->next = first;
            first->prev = last;
            iCount++;
        }
        
        void DeleteFirst()
        {
            if((first==NULL)&&(last ==NULL))
            {
                return;
            }
            else if(first==last)
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else
            {
                first = first->next;
                delete first->prev;
            }
            last->next = first;
            first->prev = last;
            iCount--;
        }
        void DeleteLast()
        {
             if((first==NULL)&&(last ==NULL))
            {
                return;
            }
            else if(first==last)
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else
            {
                last = last->prev;
                delete last->next;
            }
            last->next = first;
            first->prev = last;
            iCount--;
        }
        void Display()
        {
            PNODE temp = NULL;
            if((first==NULL)&&(last==NULL))
            {
                return;
            }
            temp = first;
            do{
                cout<<"| "<<temp->data<<" | <=> ";
                temp = temp->next;
            }while(temp!=last->next);
            cout<<"\n";
        }
        int Count()
        {
            return iCount;
        }
        void InsertAtPos(int iNo,int iPos)
        {
            PNODE temp = NULL;
            PNODE newn = NULL;
            int i = 0;
            if((iPos<1)||(iPos>iCount+1))
            {
                cout<<"Invalid Position\n";
                return;
            }
            if(iPos == 1)
            {
                InsertFirst(iNo);
            }
            else if(iPos == iCount+1)
            {
                InsertLast(iNo);
            }
            else
            {
                newn = new NODE;
                newn->data = iNo;
                newn->next = NULL;
                newn->prev = NULL;

                temp = first;
                for(i =1;i<iPos-1;i++)
                {
                    temp=temp->next;
                }
                newn->next = temp->next;
                temp->next->prev = newn;
                temp->next = newn;
                newn->prev = temp;
                iCount++;
            }
            
        }
        void DeleteAtPos(int iPos)
        {
             PNODE temp = NULL;
            int i = 0;
            if((iPos<1)||(iPos>iCount))
            {
                cout<<"Invalid Position\n";
                return;
            }
            if(iPos == 1)
            {
                DeleteFirst();
            }
            else if(iPos == iCount)
            {
                DeleteLast();
            }
            else
            {
                temp = first;
                for(i =1;i<iPos-1;i++)
                {
                    temp=temp->next;
                }
                temp->next = temp->next->next;
                delete temp->next->prev;
                temp->next->prev = temp;
            }
            iCount--;
        }
};

int main()
{
    DoublyCL obj;
    int iRet = 0;

    obj.InsertFirst(51);
    obj.InsertFirst(21);
    obj.InsertFirst(11);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.InsertLast(101);
    obj.InsertLast(111);
    obj.InsertLast(121);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    // obj.DeleteFirst();

    // obj.Display();

    // iRet = obj.Count();
    // cout<<"Number of nodes are : "<<iRet<<endl;

    // obj.DeleteLast();

    // obj.Display();

    // iRet = obj.Count();
    // cout<<"Number of nodes are : "<<iRet<<endl;

    obj.InsertAtPos(105,5);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.DeleteAtPos(5);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    return EXIT_SUCCESS;
}
