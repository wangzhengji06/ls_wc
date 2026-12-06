// Scratchpad for trying things out during the lesson.
//
// Build and run:
//   cmake -S . -B build && cmake --build build && ./build/scratch

#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <utils.hpp>

#include <array>
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <optional>
#include <print>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

int main() {
  auto [read_end, write_end] = make_pipe();

  std::println("Begin");

  const pid_t pid{fork()};
  if (pid == 0) {
    // Child process
    std::println("I'm a child process");
    std::fflush(stdout);
    dup2(write_end.get(), STDOUT_FILENO);
    execlp("ls", "-l", static_cast<char *>(nullptr));
    // end
  }
  if (pid > 0) {
    // Parent process
    const pid_t pid_2{fork()};
    std::println("I'm the parent process of {}", pid);
    waitpid(pid, nullptr, 0);
    std::println("Child process {} has exited", pid);
  } else {
    // Error
    std::perror("fork");
    return 1;
  }
}
