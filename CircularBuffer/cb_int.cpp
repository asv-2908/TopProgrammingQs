#include <iostream>

constexpr int BUFFER_SIZE = 8;

class IntCircularBuffer
{
    private:
        int buffer[BUFFER_SIZE];

        int head;
        int tail;
        int count;
    
    public:
        IntCircularBuffer()
            :head(0), tail(0), count(0)
        {    }

        bool push(int value)
        {
            if(count == BUFFER_SIZE)
                return false;

            buffer[head] = value;
            head = (head + 1) % BUFFER_SIZE;
            count++;

            return true;
        }

        bool pop(int& value)
        {
            if(count == 0)
                return false;

            value = buffer[tail];
            tail = (tail + 1) % BUFFER_SIZE;
            count--;
            return true;
        }
    
};



int main()
{
    IntCircularBuffer cb;

    cb.push(10);
    cb.push(20);
    cb.push(30);

    int value;

    while (cb.pop(value))
    {
        std::cout << value << '\n';
    }
}