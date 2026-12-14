#ifndef BLOCKLIST_HPP
#define BLOCKLIST_HPP

#include <fstream>
#include <string>
#include <cstddef>
#include <filesystem>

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
    static constexpr int size = BLOCK_SIZE / sizeof(T);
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
    static constexpr int SIZE = Nodebody<T>::size;
    std::string (*getkey)(const T&);
    void initialize() ;
    Fileheader readfileheader();
    void writefileheader(const Fileheader& header);
    Nodehead<T> readhead(long long offset);
    void writehead(long long offset, const Nodehead<T>& head);
    Nodebody<T> readbody(long long offset);
    void writebody(long long offset, const Nodebody<T>& body);
    long long addblock();
    long long findblock(const T& record);
    long long findblock(const std::string& key);
    void updatehead(long long offset, const Nodebody<T>& body, int size);
    void splitblock(long long offset,  Nodebody<T>& body, T t, int l);
    void removeblock(long long offset);
public:
    BlockList(const std::string& headfilename, const std::string& bodyfilename, std::string(*getkey)(const T&));
    ~BlockList() = default;
    bool insert(const T& t);
    bool find(const char* key, T& result);
    bool update(const char* oldkey, const T& t);
    bool remove(const char* key);
    template <class Match, class Visit>
    void traverse(Match match, Visit visit);
};

#include "BlockList.tpp"

#endif





