#include <iostream>

constexpr int BUFFER_SIZE = 8;

typedef struct SensorData
{
    int sensorId;
    float temperature;
    unsigned int timestamp;
} SensorData;

class StructCircularBuffer
{
    private:
        SensorData buffer[BUFFER_SIZE];

        int head;
        int tail;
        int count;

    public:
        StructCircularBuffer()
            :head(0), tail(0), count(0) {}
        
        bool push(const SensorData& data)
        {
            if (count == BUFFER_SIZE)
                return false;

            buffer[head] = data;

            head = (head + 1) % BUFFER_SIZE;
            count++;

            return true;
        }

        bool pop(SensorData& data)
        {
            if (count == 0)
                return false;

            data = buffer[tail];

            tail = (tail + 1) % BUFFER_SIZE;

            count--;

            return true;
        }
};

int main()
{
    StructCircularBuffer cb;

    SensorData s1{101, 28.5f, 1000};
    SensorData s2{102, 29.5f, 2000};

    cb.push(s1);
    cb.push(s2);

    SensorData received{};

    while(cb.pop(received))
    {
        std::cout << received.sensorId << " " << received.temperature << "\n";
    }
}