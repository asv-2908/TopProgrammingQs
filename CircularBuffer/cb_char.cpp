#include <iostream>

constexpr int BUFFER_SIZE = 8;

class CharCircularBuffer
{
    private:
        int buffer[BUFFER_SIZE];

        int head;
        int tail;
        int count;

    public:
        CharCircularBuffer()
            :head(0), tail(0), count(0) {}
        
        bool push(char value)
        {
            if (count == BUFFER_SIZE)
                return false;

            buffer[head] = value;

            head = (head + 1) % BUFFER_SIZE;
            count++;

            return true;
        }

        bool pop(char& value)
        {
            if (count == 0)
                return false;

            value = buffer[tail];

            tail = (tail + 1) % BUFFER_SIZE;

            count--;

            return true;
        }
};

int main()
{
    CharCircularBuffer cb;

    cb.push('A');
    cb.push('B');

    char ch;

    while (cb.pop(ch))
    {
        std::cout << ch << "\n";
    }
}