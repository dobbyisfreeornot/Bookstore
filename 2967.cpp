#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
#include <filesystem>
#include <string>
struct Record {
    char index[65];
    int value;
    public:
    friend bool operator<(const Record& a, const Record& b){
        int cmp = strcmp(a.index, b.index);
        if (cmp != 0){
            return cmp < 0;
        }
        return a.value < b.value;
    }
    friend bool operator==(const Record& a, const Record& b){
        if (strcmp(a.index, b.index) == 0 && a.value == b.value){
            return true;
        }
        return false;
    }
};
const int SIZE = 128;
struct Nodehead {
    long long next = -1;
    long long pre = -1;
    long long bodyoffset = -1;
    int size = 0;
    Record min;
    Record max;
};
struct Nodebody {
    Record data[SIZE];
};
struct Fileheader {
    long long firsthead = -1;
    long long lasthead = -1;
    long long blockcnt = 0;
};
struct BlockList {
    private:
    std::fstream headfile;
    std::fstream bodyfile;
    void initialize() {
        Fileheader header{};
        headfile.open("Nodehead.txt", std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        headfile.write(reinterpret_cast<const char*>(&header), sizeof(Fileheader));
        headfile.close();
        bodyfile.open("Nodebody.txt", std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        bodyfile.close();
    }
    Fileheader readfileheader() {
        Fileheader header{};
        headfile.seekg(0, std::ios::beg);
        headfile.read(reinterpret_cast<char*>(&header), sizeof(Fileheader));
        return header;
    }
    void writefileheader(const Fileheader& header){
        headfile.seekp(0, std::ios::beg);
        headfile.write(reinterpret_cast<const char*>(&header), sizeof(Fileheader));
    }
    Nodehead readhead(long long offset){
        Nodehead head{};
        headfile.seekg(offset, std::ios::beg);
        headfile.read(reinterpret_cast<char*>(&head), sizeof(Nodehead));
        return head;
    }
    void writehead(long long offset, const Nodehead& head){
        headfile.seekp(offset, std::ios::beg);
        headfile.write(reinterpret_cast<const char*>(&head), sizeof(Nodehead));
    }
    Nodebody readbody(long long offset){
        Nodebody body{};
        bodyfile.seekg(offset, std::ios::beg);
        bodyfile.read(reinterpret_cast<char*>(&body), sizeof(Nodebody));
        return body;
    }
    void writebody(long long offset, const Nodebody& body){
        bodyfile.seekp(offset, std::ios::beg);
        bodyfile.write(reinterpret_cast<const char*>(&body), sizeof(Nodebody));
    }
    long long addblock(){
        // Fileheader header = readfileheader();
        // Nodehead last{};
        // if (header.blockcnt != 0){
        //     last = readhead(header.lasthead);
        // }headfile.open("Nodehead.txt", std::ios::in | std::ios::out | std::ios::binary);
        headfile.seekp(0, std::ios::end);
        long long ans = headfile.tellp();
        bodyfile.seekp(0, std::ios::end);
        long long ansbody = bodyfile.tellp();
        Nodebody body{};
        Nodehead head{};
        head.bodyoffset = ansbody;
        bodyfile.write(reinterpret_cast<const char*>(&body), sizeof(Nodebody));
        headfile.write(reinterpret_cast<const char*>(&head), sizeof(Nodehead));
        // if (header.blockcnt == 0){
        //     header.firsthead = ans;
        // }
        // else{
        //     last.next = ans;
        //     writehead(header.lasthead, last);
        // }
        // header.lasthead = ans;
        // header.blockcnt++;
        // writefileheader(header);
        return ans;
    }
    long long findblock(const Record& record){
        Fileheader header = readfileheader();
        if (header.blockcnt == 0){
            return -1;
        }
        long long cur = header.firsthead;
        while (cur != -1){
            Nodehead head = readhead(cur);
            if (!(head.max < record)){
                return cur;
            }
            cur = head.next;
        }
        return header.lasthead;
    }
    void update(long long offset, const Nodebody& body, int size){
        Nodehead head = readhead(offset);
        head.size = size;
        if (size != 0){
            head.min = body.data[0];
            head.max = body.data[size - 1];
        }
        writehead(offset, head);
    }
    void splitblock(long long offset,  Nodebody& body, Record record, int l){
        int size = SIZE + 1;
        Record temp[size];
        for (int i = 0 ; i < l; i++){
            temp[i] = body.data[i];
        }
        for (int i = SIZE; i > l; i--){
            temp[i] = body.data[i - 1];
        }
        temp[l] = record;
        Fileheader header = readfileheader();
        long long offsetnew = addblock();
        Nodehead headnew = readhead(offsetnew);
        Nodehead head = readhead(offset);
        Nodebody bodynew{};
        for (int i = 65; i <= 128; i++){
            bodynew.data[i - 65] = temp[i];
        }
        for (int i = 64; i >= 0; i--){
            body.data[i] = temp[i];
        }
        writebody(head.bodyoffset, body);
        writebody(headnew.bodyoffset, bodynew);
        long long oldnext = head.next;
        head.next = offsetnew;
        headnew.pre = offset;
        headnew.next = oldnext;
        if (oldnext != -1){
            Nodehead nexthead = readhead(oldnext);
            nexthead.pre = offsetnew;
            writehead(oldnext,nexthead);
        }
        writehead(offset, head);
        writehead(offsetnew, headnew);
        update(offset, body, 65);
        update(offsetnew, bodynew, 64);
        if (oldnext == -1){
            header.lasthead = offsetnew;
        }
        header.blockcnt++;
        writefileheader(header);
    }
    void removeblock(long long offset){
        Fileheader header = readfileheader();
        Nodehead head = readhead(offset);
        long long next = head.next;
        long long pre = head.pre;
        if (pre == -1){
            header.firsthead = next;
        }
        else{
            Nodehead headpre = readhead(pre);
            headpre.next = head.next;
            writehead(pre,headpre);
        }
        if (next == -1){
            header.lasthead = pre;
        }
        else{
            Nodehead headnext = readhead(next);
            headnext.pre = head.pre;
            writehead(next,headnext);
        }
        header.blockcnt--;
        writefileheader(header);
    }
    public:
    BlockList(){
        if (!std::filesystem::exists("Nodehead.txt")){
            initialize();
        }
        headfile.open("Nodehead.txt", std::ios::in | std::ios::out | std::ios::binary);
        bodyfile.open("Nodebody.txt", std::ios::in | std::ios::out | std::ios::binary);
    }
    void insert(const Record& record){
        Fileheader header = readfileheader();
        long long offset;
        if (header.blockcnt == 0){
            offset = addblock();
            header.firsthead = offset;
            header.lasthead = offset;
            header.blockcnt = 1;
            writefileheader(header);
        }
        else {
            offset = findblock(record);
        }
        Nodehead head = readhead(offset);
        Nodebody body = readbody(head.bodyoffset);
        int size = head.size;
        int l = 0 , r = size;
        while (l < r){
            int m = (r + l) / 2;
            if (body.data[m] < record){
                l = m + 1;
            }
            else {
                r = m;
            }
        }
        if (l < size && body.data[l] == record){
            return;
        }
        if (size < SIZE){
            for (int i = size; i > l; i--){
                body.data[i] = body.data[i - 1];
            }
            body.data[l] = record;
            size++;
            writebody(head.bodyoffset, body);
            update(offset, body, size);
        }
        else{
            splitblock(offset, body, record, l);
        }
    }
    std::vector<int> find(const char* index){
        std::vector<int> ans{};
        Fileheader header = readfileheader();
        if (header.blockcnt == 0){
            return ans;
        }
        Record temp{};
        strcpy(temp.index, index);
        temp.value = 0;
        long long offset = findblock(temp);
        bool cont = true;
        while(cont){
            cont = false;
            Nodehead head = readhead(offset);
            Nodebody body = readbody(head.bodyoffset);
            if (head.size == 0){
                cont = true;
                offset = head.next;
                if (head.next == -1){
                    break;
                }
                continue;
            }
            for (int i = 0; i < head.size; i++){
                if (strcmp(body.data[i].index, index) == 0){
                    ans.push_back(body.data[i].value);
                    if (i == head.size - 1){
                        cont = true;
                    }
                }
                if (strcmp(body.data[i].index, index) > 0){
                    break;
                }
                if (strcmp(body.data[i].index, index) < 0 && i == head.size - 1){
                    cont = true;
                }
            }
            offset = head.next;
            if (head.next == -1){
                break;
            }
        }
        return ans;
    }
    void deleterecord(const char* index, int value){
        Fileheader header = readfileheader();
        if (header.blockcnt == 0){
            return;
        }
        Record record{};
        strcpy(record.index, index);
        record.value = value;
        long long offset = findblock(record);
        Nodehead head = readhead(offset);
        Nodebody body = readbody(head.bodyoffset);
        int size = head.size;
        int l = 0 , r = size;
        while (l < r){
            int m = (r + l) / 2;
            if (body.data[m] < record){
                l = m + 1;
            }
            else {
                r = m;
            }
        }
        if (l < size && body.data[l] == record){
            for (int i = l; i < size - 1; i++){
                body.data[i] = body.data[i + 1];
            }
            size--;
            if (size == 0){
                removeblock(offset);
            }
            else {
                update(offset, body, size);
                writebody(head.bodyoffset, body);
            }
        }
        else{
            return;
        }
    }
};
int main(){
    BlockList list;
    int n;
    std::cin >> n;
    for (int i = 0; i < n; i++){
        std::string command;
        std::cin >> command;
        if (command == "insert"){
            Record record{};
            std::string index;
            std::cin >> index >> record.value;
            strcpy(record.index, index.c_str());
            list.insert(record);
        }
        else if (command == "find"){
            std::string index;
            std::cin >> index;
            std::vector<int> ans = list.find(index.c_str());
            if (ans.empty()){
                std::cout << "null";
            }
            else{
                for (int j = 0; j < ans.size(); j++){
                    if (j != 0){
                        std::cout << ' ';
                    }
                    std::cout << ans[j];
                }
            }
            std::cout << '\n';
        }
        else if (command == "delete"){
                std::string index;
                int value;
                std::cin >> index >> value;
                list.deleterecord(index.c_str(), value);
            }
    }
}
