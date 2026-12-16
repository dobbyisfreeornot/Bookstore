#include <fstream>
template <class T> void BlockList<T>::initialize() {
  Fileheader header{};
  headfile.open(headfilename, std::ios::in | std::ios::out | std::ios::binary |
                                  std::ios::trunc);
  headfile.write(reinterpret_cast<const char *>(&header), sizeof(Fileheader));
  headfile.close();
  bodyfile.open(bodyfilename, std::ios::in | std::ios::out | std::ios::binary |
                                  std::ios::trunc);
  bodyfile.close();
}
template <class T> Fileheader BlockList<T>::readfileheader() {
  Fileheader header{};
  headfile.seekg(0, std::ios::beg);
  headfile.read(reinterpret_cast<char *>(&header), sizeof(Fileheader));
  return header;
}
template <class T>
void BlockList<T>::writefileheader(const Fileheader &header) {
  headfile.seekp(0, std::ios::beg);
  headfile.write(reinterpret_cast<const char *>(&header), sizeof(Fileheader));
}
template <class T> Nodehead<T> BlockList<T>::readhead(long long offset) {
  Nodehead<T> head{};
  headfile.seekg(offset, std::ios::beg);
  headfile.read(reinterpret_cast<char *>(&head), sizeof(Nodehead<T>));
  return head;
}
template <class T>
void BlockList<T>::writehead(long long offset, const Nodehead<T> &head) {
  headfile.seekp(offset, std::ios::beg);
  headfile.write(reinterpret_cast<const char *>(&head), sizeof(Nodehead<T>));
}
template <class T> Nodebody<T> BlockList<T>::readbody(long long offset) {
  Nodebody<T> body{};
  bodyfile.seekg(offset, std::ios::beg);
  bodyfile.read(reinterpret_cast<char *>(&body), sizeof(Nodebody<T>));
  return body;
}
template <class T>
void BlockList<T>::writebody(long long offset, const Nodebody<T> &body) {
  bodyfile.seekp(offset, std::ios::beg);
  bodyfile.write(reinterpret_cast<const char *>(&body), sizeof(Nodebody<T>));
}
template <class T> long long BlockList<T>::addblock() {
  headfile.seekp(0, std::ios::end);
  long long ans = headfile.tellp();
  bodyfile.seekp(0, std::ios::end);
  long long ansbody = bodyfile.tellp();
  Nodebody<T> body{};
  Nodehead<T> head{};
  head.bodyoffset = ansbody;
  bodyfile.write(reinterpret_cast<const char *>(&body), sizeof(Nodebody<T>));
  headfile.write(reinterpret_cast<const char *>(&head), sizeof(Nodehead<T>));
  return ans;
}
template <class T> long long BlockList<T>::findblock(const T &t) {
  return findblock(getkey(t));
}
template <class T> long long BlockList<T>::findblock(const std::string &key) {
  Fileheader header = readfileheader();
  if (header.blockcnt == 0) {
    return -1;
  }
  Nodehead<T> last = readhead(header.lasthead);
  if (getkey(last.max) < key){
    return header.lasthead;
  }
  Nodehead<T> first = readhead(header.firsthead);
  if (!(getkey(first.max) < key)){
    return header.firsthead;
  }
  long long cur = first.next;
  while (cur != -1) {
    Nodehead<T> head = readhead(cur);
    if (!(getkey(head.max) < key)) {
      return cur;
    }
    cur = head.next;
  }
  return header.lasthead;
}
template <class T>
void BlockList<T>::updatehead(long long offset, const Nodebody<T> &body,
                              int size) {
  Nodehead<T> head = readhead(offset);
  head.size = size;
  if (size != 0) {
    head.min = body.data[0];
    head.max = body.data[size - 1];
  }
  writehead(offset, head);
}
template <class T>
void BlockList<T>::splitblock(long long offset, Nodebody<T> &body, T t,
                              int l) {
  T temp[SIZE + 1];
  for (int i = 0; i < l; i++) {
    temp[i] = body.data[i];
  }
  for (int i = SIZE; i > l; i--) {
    temp[i] = body.data[i - 1];
  }
  temp[l] = t;
  int leftsize = (SIZE + 1) / 2;
  int rightsize = (SIZE + 1) - leftsize;
  Fileheader header = readfileheader();
  long long offsetnew = addblock();
  Nodehead<T> headnew = readhead(offsetnew);
  Nodehead<T> head = readhead(offset);
  Nodebody<T> bodynew{};
  for (int i = 0; i < rightsize; i++) {
    bodynew.data[i] = temp[i + leftsize];
  }
  for (int i = 0; i < leftsize; i++) {
    body.data[i] = temp[i];
  }
  writebody(head.bodyoffset, body);
  writebody(headnew.bodyoffset, bodynew);
  long long oldnext = head.next;
  head.next = offsetnew;
  headnew.pre = offset;
  headnew.next = oldnext;
  if (oldnext != -1) {
    Nodehead<T> nexthead = readhead(oldnext);
    nexthead.pre = offsetnew;
    writehead(oldnext, nexthead);
  }
  writehead(offset, head);
  writehead(offsetnew, headnew);
  updatehead(offset, body, leftsize);
  updatehead(offsetnew, bodynew, rightsize);
  if (oldnext == -1) {
    header.lasthead = offsetnew;
  }
  header.blockcnt++;
  writefileheader(header);
}
template <class T> void BlockList<T>::removeblock(long long offset) {
  Fileheader header = readfileheader();
  Nodehead<T> head = readhead(offset);
  long long next = head.next;
  long long pre = head.pre;
  if (pre == -1) {
    header.firsthead = next;
  } else {
    Nodehead<T> headpre = readhead(pre);
    headpre.next = next;
    writehead(pre, headpre);
  }
  if (next == -1) {
    header.lasthead = pre;
  } else {
    Nodehead<T> headnext = readhead(next);
    headnext.pre = pre;
    writehead(next, headnext);
  }
  header.blockcnt--;
  if (header.blockcnt == 0) {
    header.firsthead = -1;
    header.lasthead = -1;
  }
  writefileheader(header);
}

template <class T>
BlockList<T>::BlockList(const std::string &headfilename,
                        const std::string &bodyfilename,
                        std::string (*getkey)(const T &)) {
  this->headfilename = headfilename;
  this->bodyfilename = bodyfilename;
  this->getkey = getkey;
  {
    std::ifstream probe(headfilename, std::ios::binary);
    if (!probe.good()){
        initialize();
    }
  }
  headfile.open(headfilename, std::ios::in | std::ios::out | std::ios::binary);
  bodyfile.open(bodyfilename, std::ios::in | std::ios::out | std::ios::binary);
}
template <class T> bool BlockList<T>::insert(const T &t) {
  Fileheader header = readfileheader();
  long long offset;
  if (header.blockcnt == 0) {
    offset = addblock();
    header.firsthead = offset;
    header.lasthead = offset;
    header.blockcnt = 1;
    writefileheader(header);
  } else {
    offset = findblock(t);
  }
  Nodehead<T> head = readhead(offset);
  Nodebody<T> body = readbody(head.bodyoffset);
  std::string key = getkey(t);
  int size = head.size;
  int l = 0, r = size;
  while (l < r) {
    int m = (r + l) / 2;
    if (getkey(body.data[m]) < key) {
      l = m + 1;
    } else {
      r = m;
    }
  }
  if (l < size && getkey(body.data[l]) == key) {
    return false;
  }
  if (size < SIZE) {
    for (int i = head.size; i > l; i--) {
      body.data[i] = body.data[i - 1];
    }
    body.data[l] = t;
    size++;
    writebody(head.bodyoffset, body);
    updatehead(offset, body, size);
  } else {
    splitblock(offset, body, t, l);
  }
  return true;
}
template <class T> bool BlockList<T>::find(const char *key, T &result) {
  long long offset = findblock(std::string(key));
  if (offset == -1) {
    return false;
  }
  Nodehead<T> head = readhead(offset);
  Nodebody<T> body = readbody(head.bodyoffset);
  int l = 0;
  int r = head.size;
  while (l < r) {
    int mid = (l + r) / 2;
    if (getkey(body.data[mid]) < key) {
      l = mid + 1;
    } else {
      r = mid;
    }
  }
  if (l < head.size && getkey(body.data[l]) == key) {
    result = body.data[l];
    return true;
  }
  return false;
}
template <class T> bool BlockList<T>::remove(const char *key) {
  long long offset = findblock(std::string(key));
  if (offset == -1) {
    return false;
  }
  Nodehead<T> head = readhead(offset);
  Nodebody<T> body = readbody(head.bodyoffset);
  int size = head.size;
  int l = 0, r = size;
  while (l < r) {
    int m = (r + l) / 2;
    if (getkey(body.data[m]) < key) {
      l = m + 1;
    } else {
      r = m;
    }
  }
  if (l >= size || getkey(body.data[l]) != key) {
    return false;
  }
  for (int i = l; i < size - 1; i++) {
    body.data[i] = body.data[i + 1];
  }
  size--;
  if (size == 0) {
    removeblock(offset);
  } else {
    updatehead(offset, body, size);
    writebody(head.bodyoffset, body);
  }
  return true;
}
template <class T>
template <class Match, class Visit>
void BlockList<T>::traverse(Match match, Visit visit) {
  Fileheader header = readfileheader();
  long long cur = header.firsthead;
  while (cur != -1) {
    Nodehead<T> head = readhead(cur);
    Nodebody<T> body = readbody(head.bodyoffset);
    for (int i = 0; i < head.size; i++) {
      if (match(body.data[i])) {
        visit(body.data[i]);
      }
    }
    cur = head.next;
  }
}
template <class T>
bool BlockList<T>::update(const char *oldkey, const T &record) {
  T oldrecord{};
  if (!find(oldkey, oldrecord)) {
    return false;
  }
  std::string newkey = getkey(record);
  if (newkey == oldkey) {
    long long offset = findblock(std::string(oldkey));
    if (offset == -1) {
      return false;
    }
    Nodehead<T> head = readhead(offset);
    Nodebody<T> body = readbody(head.bodyoffset);
    int l = 0;
    int r = head.size;
    while (l < r) {
      int mid = (l + r) / 2;
      if (getkey(body.data[mid]) < oldkey) {
        l = mid + 1;
      } else {
        r = mid;
      }
    }
    if (l >= head.size || getkey(body.data[l]) != oldkey) {
      return false;
    }
    body.data[l] = record;
    writebody(head.bodyoffset, body);
    updatehead(offset, body, head.size);
    return true;
  }
  T temp{};
  if (find(newkey.c_str(), temp)) {
    return false;
  }
  if (!remove(oldkey)) {
    return false;
  }
  if (!insert(record)) {
    insert(oldrecord);
    return false;
  }
  return true;
}
