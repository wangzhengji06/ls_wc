#include "utils.hpp"
#include <array>
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <fcntl.h>
#include <print>
#include <string>
#include <string_view>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>
#include <utility>
#include <vector>

class ChildProcess {
public:
  explicit ChildProcess(pid_t pid) noexcept : m_pid{pid} {}
  ChildProcess(const ChildProcess &) = delete;
  ChildProcess &operator=(const ChildProcess &) = delete;
  ~ChildProcess() { ::waitpid(m_pid, nullptr, 0); }

private:
  pid_t m_pid;
};
pid_t spawn(std::vector<std::string> command, FileDescriptor source,
            int target) {
  std::vector<char *> arguments{};
  for (std::string &word : command) {
    arguments.push_back(word.data());
  }
  arguments.push_back(nullptr);
  const pid_t pid{::fork()};
  if (pid == -1) {
    throw_errno("fork");
  }
  if (pid == 0) {
    if (::dup2(source.get(), target) == -1) {
      std::perror("dup2");
      ::_exit(127);
    }
    ::execvp(arguments[0], arguments.data());
    std::perror(arguments[0]);
    ::_exit(127);
  }
  return pid;
}

int main() {
  Pipe pipe{make_pipe()};
  const ChildProcess left{
      spawn({"ls", "-l"}, std::move(pipe.write_end), STDOUT_FILENO)};
  const ChildProcess right{
      spawn({"sort", "-r"}, std::move(pipe.read_end), STDIN_FILENO)};
}
