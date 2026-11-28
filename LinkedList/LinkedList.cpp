#include <iostream>
#include <stdexcept>

using namespace std;

class Node
{
public:
    Node *prev;
    Node *next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node *head;
    Node *tail;
    int index;

public:
    LinkedList()
    {
        head = tail = NULL;
        index = -1;
    }

    void add(int data)
    {
        Node *node = new Node(data);
        index = index + 1;
        if (head == NULL)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void display()
    {
        Node *current = head;
        if (current == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    bool searchNodeBydata(int data)
    {
        return getNodeUsingData(data) != NULL;
    }

    void removeNode(int data)
    {
        Node *node = getNodeUsingData(data);
        if (node == NULL)
        {
            cout << "Element Not found to delete" << endl;
            return;
        }
        index = index - 1;
        if (node == head)
        {
            if (tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        else if (node == tail)
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else
        {
            Node *C = node->next;
            Node *B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
    }

    ~LinkedList()
    {
        Node *current = head;
        Node *currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            removeNode(currentold->data);
        }
        head = tail = NULL;
    }

    // 1- insert node after given node
    void InsertAfter(int data, int afterData)
    {
        Node *node = getNodeUsingData(afterData);
        if (node == NULL)
        {
            cout << "Element Not found to insert after" << endl;
            return;
        }
        Node *newNode = new Node(data);
        newNode->prev = node;
        newNode->next = node->next;
        if (node == tail)
        {
            tail = newNode;
        }
        else
        {
            node->next->prev = newNode;
        }
        node->next = newNode;
        index = index + 1;
    }

    // 2- insert node before given node
    void InsertBefore(int data, int beforeData)
    {
        Node *node = getNodeUsingData(beforeData);
        if (node == NULL)
        {
            cout << "Element Not found to insert before" << endl;
            return;
        }
        Node *newNode = new Node(data);
        newNode->next = node;
        newNode->prev = node->prev;
        if (node == head)
        {
            head = newNode;
        }
        else
        {
            node->prev->next = newNode;
        }
        node->prev = newNode;
        index = index + 1;
    }

    // 3- get number of nodes
    int GetCount()
    {
        return index + 1;
    }

    // 4.a- get data by index
    int GetDataByIndex(int pos)
    {
        if (pos < 0 || pos >= GetCount())
        {
            throw out_of_range("Index out of range");
        }
        Node *current = head;
        for (int i = 0; i < pos; i++)
        {
            current = current->next;
        }
        return current->data;
    }

    // 4.b- overload operator []
    int operator[](int pos)
    {
        return GetDataByIndex(pos);
    }

private:
    Node *getNodeUsingData(int data)
    {
        Node *current = head;
        while (current != NULL)
        {
            if (current->data == data)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }
};

int main()
{
    LinkedList l;
    l.add(10);
    l.add(50);
    l.add(80);
    l.display();

    l.InsertAfter(60, 50);
    l.display();
    l.InsertBefore(5, 10);
    l.display();
    l.InsertAfter(90, 80);
    l.display();

    cout << "Count: " << l.GetCount() << endl;
    cout << l.GetDataByIndex(0) << endl;
    cout << l.GetDataByIndex(2) << endl;
    cout << l[1] << " " << l[5] << endl;

    return 0;
}
