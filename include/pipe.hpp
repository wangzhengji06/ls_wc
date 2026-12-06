#pragma once
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
// Waits for the child in the destructor, like std::jthread joins.
class ChildProcess {
public:
  explicit ChildProcess(pid_t pid) noexcept : m_pid{pid} {}

  ChildProcess(const ChildProcess &) = delete;

  ChildProcess &operator=(const ChildProcess &) = delete;

  ~ChildProcess() { wait(); }

  int wait() noexcept {
    if (m_pid > 0) {
      int status{0};
      pid_t result{::waitpid(m_pid, &status, 0)};
      while (result == -1 && errno == EINTR) {
        result = ::waitpid(m_pid, &status, 0);
      }
      m_pid = -1;
      if (result == -1) {
        m_exit_code = -1;
      } else if (WIFEXITED(status)) {
        m_exit_code = WEXITSTATUS(status);
      } else {
        m_exit_code = 128 + WTERMSIG(status);
      }
    }
    return m_exit_code;
  }

private:
  pid_t m_pid;
  int m_exit_code{-1};
};
