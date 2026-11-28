#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

template <typename T>
class MyVector
{
private:
    T *data;
    int size;
    int capacity;

    void resize()
    {
        int newCapacity = capacity * 2;
        T *newData = new T[newCapacity];
        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    MyVector()
    {
        capacity = 2;
        size = 0;
        data = new T[capacity];
    }

    ~MyVector()
    {
        delete[] data;
    }

    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    // 1- push_back
    void push_back(const T &value)
    {
        if (size == capacity)
        {
            resize();
        }
        data[size] = value;
        size++;
    }

    // 2- pop_back
    void pop_back()
    {
        if (size > 0)
        {
            size--;
        }
    }

    // 3- clear
    void clear()
    {
        size = 0;
    }

    // 4- operator[]
    T &operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }
};

class Customer
{
public:
    int id;
    string name;

    Customer() : id(0), name("") {}
    Customer(int id, string name) : id(id), name(name) {}

    void print() const
    {
        cout << "Customer(" << id << ", " << name << ")" << endl;
    }
};

int main()
{
    MyVector<int> v;
    for (int i = 1; i <= 9; i++)
    {
        v.push_back(i * 10);
        cout << "size=" << v.getSize() << " capacity=" << v.getCapacity() << endl;
    }
    v[0] = 99;
    cout << v[0] << " " << v[8] << endl;
    v.pop_back();
    cout << "size=" << v.getSize() << endl;
    v.clear();
    cout << "size=" << v.getSize() << " capacity=" << v.getCapacity() << endl;

    MyVector<double> d;
    d.push_back(1.5);
    d.push_back(2.5);
    d.push_back(3.5);
    cout << d[2] << endl;

    MyVector<Customer> c;
    c.push_back(Customer(1, "Ali"));
    c.push_back(Customer(2, "Sara"));
    c.push_back(Customer(3, "Omar"));
    c[1].print();
    c[2].name = "Omar Updated";
    c[2].print();

    return 0;
}
