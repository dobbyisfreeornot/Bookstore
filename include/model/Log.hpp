#ifndef LOG_HPP
#define LOG_HPP

struct Log{
  long long id;
  char userid[31];
  int privilege;
  char cmd[256];
};
#endif
