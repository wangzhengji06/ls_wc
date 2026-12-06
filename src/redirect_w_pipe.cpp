#include <cstdio>

#include <print>

#include <fcntl.h>

#include "utils.hpp"

// ls -l | wc -l
int main() {
  const FileDescriptor file{
    open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644)};
  if (file.get() == -1) {
    std::perror("open");
    return 1;
  }

  dup2(file.get(), STDOUT_FILENO);
  std::println("this goes to out.txt");

}
