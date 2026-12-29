#include<iostream>
using namespace std;

#pragma pack(1)
struct node 
{
    int data;
    struct node* next;
};

typedef struct node NODE;
typedef struct node* PNODE;

#pragma pack(1)
class SinglyCL
{
    public:
        PNODE first;
        PNODE last;
        int iCount;

        SinglyCL()
        {
            cout<<"Object Created Succesfully\n";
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

            if((first==NULL) && (last == NULL))
            {
                first = newn;
                last = newn;
            }
            else
            {
                newn->next = first;
                first = newn;
            }
            last->next = first;
            iCount++;
        }

        void InsertLast(int iNo)
        {
            PNODE newn = NULL;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;

            if((first==NULL) && (last == NULL))
            {
                first = newn;
                last = newn;
            }
            else
            {
                last->next = newn;
                last = newn; // last = last->next;
            }
            last->next = first;
            iCount++;
        }

        void InsertAtPos(int iNo,int iPos)
        {
            PNODE temp = NULL;
            PNODE newn = NULL;
            int i = 0;
            if((iPos<1 )||(iPos>iCount+1))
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

                temp=first;
                for(i = 1;i<iPos-1;i++)
                {
                    temp = temp->next;
                }
                newn->next = temp->next;
                temp->next = newn;
                iCount++;
            }

        }

        void DeleteFirst()
        {
            if((first == NULL)&&(last == NULL))
            {
                return;
            }
            else if(first == last)
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else
            {
                first = first->next;
                free(last->next);
                last->next = first;
            }
            iCount--;
        }

        void DeleteLast()
        {
            PNODE temp = NULL;
            if((first == NULL)&&(last == NULL))
            {
                return;
            }
            else if(first == last)
            {
                delete first;
                first = NULL;
                last = NULL;
            }
            else
            {
                temp = first;
                while(temp->next!=last)
                {
                    temp = temp->next;
                }
                free(temp->next);
                last = temp;
                last->next = first;
            }
            iCount--;
        }

        void DeleteAtPos(int iPos)
        {
             PNODE temp = NULL;
            PNODE target = NULL;
            int i = 0;
            if((iPos<1 )||(iPos>iCount))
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
                temp=first;
                for(i = 1;i<iPos-1;i++)
                {
                    temp = temp->next;
                }
                target = temp->next;
                temp->next = temp->next->next;
                free(target);
                iCount--;
            }
        }

        void Display()
        {
            if((first == NULL) ||( last == NULL))
            {
                return;
            }
            PNODE temp = NULL;
            temp = first;
            do
            {
                cout<<"| "<<temp->data<<" | -> ";
                temp = temp->next;
            } while (temp->next!=first);
            cout<<"\n";
        }

        int Count()
        {
            return iCount;
        }
};

int main()
{
    SinglyCL obj;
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

    obj.DeleteFirst();

    obj.Display();
    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.DeleteLast();

    obj.Display();
    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

//    obj.InsertAtPos(105,5);

//     obj.Display();
//     iRet = obj.Count();
//     cout<<"Number of nodes are : "<<iRet<<endl;

//     obj.DeleteAtPos(5);

//     obj.Display();
//     iRet = obj.Count();
//     cout<<"Number of nodes are : "<<iRet<<endl;
    return EXIT_SUCCESS;
}

