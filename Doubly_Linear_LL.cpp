#include<iostream>
using namespace std;

#pragma pack(1)
struct node
{
    int data;
    struct node* next;
    struct node* prev;
};

typedef struct node NODE;
typedef struct node* PNODE;

#pragma pack(1) 
class DoublyLL
{
    public:
        PNODE first;
        int iCount;

        DoublyLL()
        {
            cout<<"Object of DoublyLL gets created succesfully"<<endl;
            first = NULL;
            iCount = 0;
        }

        void InsertFirst(int iNo)  
        {
            PNODE newn = NULL;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if(this->first==NULL)
            {
                this->first = newn;
            }
            else
            {
                newn->next = this->first;
                this->first->prev = newn;
                this->first = newn;
            }
           ( this->iCount)++;
        }
        void InsertLast(int iNo)
        {
            PNODE newn = NULL;
            PNODE temp = NULL;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if(this->first==NULL)
            {
                this->first = newn;
            }
            else
            {
                temp = this->first;
                while(temp->next!=NULL)
                {
                    temp = temp->next;
                }
                temp->next = newn;
                newn->prev = temp;
            }
            ( this->iCount)++;
        }
        void InsertAtPos(int iNo,int iPos)
        {
            PNODE newn = NULL;
            PNODE temp = NULL;
            int i = 0;
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;
           if((iPos < 1) || (iPos>(this->iCount+1)))
           {
                cout<<"Invalid Position\n";
                return;
           }
           if(iPos == 1)
           {
            InsertFirst(iNo);
           }
           else if(iPos == (this->iCount+1))
           {
             InsertLast(iNo);
           }
           else
           {
              temp = this->first;
              for(i = 1;i<iPos-1;i++)
              {
                 temp = temp->next;
              }
              newn->next = temp->next;
              temp->next->prev = newn;
              temp->next = newn;
              newn->prev = temp;
              (this->iCount)++;
           }
        }
        void DeleteFirst()
        {
            PNODE temp = NULL;
            if(this->first == NULL)
            {
                return;
            }
            else if(this->first->next == NULL)
            {
                delete this->first;
                this->first = NULL;
            }
            else
            {
                temp = this->first;
                this->first = this->first->next;
                this->first->prev = NULL;
            }
            (this->iCount)--;
        }
        void DeleteLast()
        {
            PNODE temp = NULL;
            if(this->first == NULL)
            {
                return;
            }
            else if(this->first->next == NULL)
            {
                delete this->first;
                this->first = NULL;
            }
            else
            {
                temp = this->first;
                while(temp->next->next!=NULL)
                {
                    temp = temp->next;
                }
                delete temp->next;
                temp->next = NULL;
            }
            (this->iCount)--;
        }
        void DeleteAtPos(int iPos)
        {
            PNODE target = NULL;
            PNODE temp = NULL;
            int i = 0;
           if((iPos < 1) || (iPos>(this->iCount)))
           {
                cout<<"Invalid Position\n";
                return;
           }
           if(iPos == 1)
           {
            DeleteFirst();
           }
           else if(iPos == (this->iCount))
           {
             DeleteLast();
           }
           else
           {
              temp = this->first;
              for(i = 1;i<iPos-1;i++)
              {
                 temp = temp->next;
              }
              temp->next = temp->next->next;
              delete temp->next->prev;
              temp->next->prev = temp;
              (this->iCount)--;
           }
        }
        void Display()
        {
            PNODE temp = NULL;
            temp = this->first;
            cout<<"NULL <=> ";
            while (temp!=NULL)
            {
                cout<<"| "<<temp->data<<" | <=> ";
                temp = temp->next;
            }
            cout<<"NULL\n";
        }
        int Count()
        {
            return iCount;  //TC = O(1)
        }    
};

int main()
{
     DoublyLL obj;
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
