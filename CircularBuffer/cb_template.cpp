#include <iostream>

struct SensorData
{
    int sensorId;
    float temperature;
    unsigned int timestamp;
};

template<typename T, int SIZE>
class CircularBuffer
{
    private:
        T buffer[SIZE];

        int head = 0;
        int tail = 0;
        int count = 0;

    public:
        bool push(const T& value)
        {
            if (count == SIZE)
                return false;

            buffer[head] = value;
            head = (head + 1) % SIZE;
            count++;

            return true;
        }

        bool pop(T& value)
        {
            if (count == 0)
                return false;

            value = buffer[tail];
            tail = (tail + 1) % SIZE;
            count--;

            return true;
        }
};

int main()
{
    CircularBuffer<int, 5> intBuffer;
    intBuffer.push(10);
    intBuffer.push(20);
    intBuffer.push(30);

    int value = 0;
    while (intBuffer.pop(value))
    {
        std::cout << value << " ";
    }
    std::cout << "\n";

    CircularBuffer<char, 10> charBuffer;
    charBuffer.push('A');
    charBuffer.push('B');
    charBuffer.push('C');

    char ch = '\0';
    while (charBuffer.pop(ch))
    {
        std::cout << ch << " ";
    }
    std::cout << "\n";

    CircularBuffer<SensorData, 10> sensorBuffer;
    sensorBuffer.push({101, 28.5f, 1000});
    sensorBuffer.push({102, 29.5f, 2000});

    SensorData sample{};
    while (sensorBuffer.pop(sample))
    {
        std::cout << sample.sensorId << " " << sample.temperature << " "
                  << sample.timestamp << "\n";
    }
}