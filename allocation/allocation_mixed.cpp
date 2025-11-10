#include <chrono>
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

namespace {

constexpr std::size_t CHUNK_SIZE = 1024ull * 1024ull * 1024ull; // 1GB
constexpr std::size_t CHUNK_COUNT = 16;
constexpr std::size_t SLEEP_INTERVAL_MS = 1000;
constexpr const char* FILE_NAME = "demo_file";

class Chunk {
public:
    explicit Chunk(std::size_t size) : size_(size), data_(new char[size]) {}
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;
    ~Chunk() { delete[] data_; }

    void touch(char value) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = value;
        }
    }

    const char* data() const { return data_; }
    std::size_t size() const { return size_; }

private:
    std::size_t size_;
    char* data_;
};

void write_chunk(int fd, const Chunk& chunk, off_t offset) {
    std::size_t total_written = 0;
    while (total_written < chunk.size()) {
        ssize_t bytes = ::pwrite(fd,
                                 chunk.data() + total_written,
                                 chunk.size() - total_written,
                                 offset + static_cast<off_t>(total_written));
        if (bytes < 0) {
            throw std::runtime_error(std::string("pwrite failed: ") + std::strerror(errno));
        }
        total_written += static_cast<std::size_t>(bytes);
    }
}

} // namespace

int main() {
    const off_t total_size = static_cast<off_t>(CHUNK_SIZE * CHUNK_COUNT);
    int fd = ::open(FILE_NAME, O_CREAT | O_RDWR, 0644);
    if (fd < 0) {
        std::cerr << "Failed to open " << FILE_NAME << ": " << std::strerror(errno) << std::endl;
        return 1;
    }

    if (::ftruncate(fd, total_size) != 0) {
        std::cerr << "Failed to resize " << FILE_NAME << ": " << std::strerror(errno) << std::endl;
        ::close(fd);
        return 1;
    }

    std::vector<std::unique_ptr<Chunk>> chunks;
    chunks.reserve(CHUNK_COUNT);

    for (std::size_t i = 0; i < CHUNK_COUNT; ++i) {
        std::cout << "Allocating chunk " << i + 1 << " of " << CHUNK_COUNT << std::endl;
        auto chunk = std::make_unique<Chunk>(CHUNK_SIZE);
        chunk->touch(static_cast<char>(i % 256));

        try {
            write_chunk(fd, *chunk, static_cast<off_t>(i * CHUNK_SIZE));
        } catch (const std::exception& ex) {
            std::cerr << "Failed to write chunk " << i + 1 << ": " << ex.what() << std::endl;
            ::close(fd);
            return 1;
        }

        chunks.push_back(std::move(chunk));
        std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_INTERVAL_MS));
    }

    ::close(fd);
    std::cout << "In-memory and file-backed allocations complete." << std::endl;
    return 0;
}
