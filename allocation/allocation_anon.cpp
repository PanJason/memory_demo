#include <cstddef>
#include <vector>
#include <thread>
#include <iostream>

const size_t CHUNK_SIZE = 1024 * 1024 * 1024; // 1GB
const size_t SLEEP_INTERVAL_MS = 1000; // 1 second
const size_t MAX_CHUNKS = 100;

class Chunk {
private:
    size_t size_;
    char* data_;
public:
    Chunk(size_t size) : size_(size), data_(new char[size]) {}
    void setDataAll(char value) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = value;
        }
    }
    ~Chunk() { delete[] data_; }
};

int main (int argc, char** argv) {
    // Your code here
    std::vector<Chunk*> chunks;
    for (size_t i = 0; i < MAX_CHUNKS; ++i) {
        std::cout<<"Allocating chunk " << i + 1 << " of " << MAX_CHUNKS << std::endl;
        chunks.push_back(new Chunk(CHUNK_SIZE));
        chunks.back()->setDataAll(static_cast<char>(i % 256));
        std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_INTERVAL_MS));
    };

    return 0;
}