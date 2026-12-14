#ifndef BLOCKLIST_HPP
#define BLOCKLIST_HPP

#include <fstream>
#include <string>
#include <vector>
#include <cstddef>

constexpr std::size_t BLOCK_SIZE = 4096;

template <class T>
struct Nodehead {
    long long next = -1;
    long long pre = -1;
    long long bodyoffset = -1;
    int size = 0;
    T min;
    T max;
};
template<class T>
struct Nodebody {
    static const int size = BLOCK_SIZE / sizeof(T);
    T data[size];
};
struct Fileheader {
    long long firsthead = -1;
    long long lasthead = -1;
    long long blockcnt = 0;
};
template <class T>
class BlockList {
private:
    std::fstream headfile;
    std::fstream bodyfile;
    std::string headfilename;
    std::string bodyfilename;
    Fileheader fileheader;
    void initialize() ;
    Fileheader readfileheader();
    void writefileheader(const Fileheader& header);
    Nodehead<T> readhead(long long offset);
    void writehead(long long offset, const Nodehead<T>& head);
    Nodebody<T> readbody(long long offset);
    void writebody(long long offset, const Nodebody<T>& body);
    long long addblock();
    long long findblock(const T& record);
    void updatehead(long long offset, const Nodebody<T>& body, int size);
    void splitblock(long long offset,  Nodebody<T>& body, T record, int l);
    void removeblock(long long offset);
    public:
    BlockList(const std::string& headfilename, const std::string& bodyfilename);
    ~BlockList() = default;
    bool insert(const T& record);
    std::vector<T> find(const char* key);
    bool update(const T& record);
    bool remove(const char* index);
};

#endif
