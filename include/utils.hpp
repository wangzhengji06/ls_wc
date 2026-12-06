#pragma once
#include <utility>

#include <array>
#include <fcntl.h>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>

// a wrapper of the fd, unix file descriptor that manages the conection to
// something
class FileDescriptor {
public:
  explicit FileDescriptor(int fd) noexcept : m_fd{fd} {}

  FileDescriptor(FileDescriptor &&other) noexcept
      : m_fd{std::exchange(other.m_fd, -1)} {}

  FileDescriptor(const FileDescriptor &) = delete;
  FileDescriptor &operator=(const FileDescriptor &) = delete;

  ~FileDescriptor() {
    if (m_fd >= 0) {
      ::close(m_fd);
    }
  }

  [[nodiscard]] int get() const noexcept { return m_fd; }

private:
  int m_fd;
};

// Pipe that defines two FileDescriptor read_end, write_end.
struct Pipe {
  FileDescriptor read_end;
  FileDescriptor write_end;
};

// translate the unix error code as a C++ exception
[[noreturn]] inline void throw_errno(const char *what) {
  throw std::system_error{errno, std::generic_category(), what};
}

// Closing its own duplicated end source.
inline void set_close_on_exec(const FileDescriptor &fd) {
  if (::fcntl(fd.get(), F_SETFD, FD_CLOEXEC) == -1) {
    throw_errno("fcntl");
  }
}

// Create a pipe struct
inline Pipe make_pipe() {
  std::array<int, 2> fds{};
  if (::pipe(fds.data()) == -1) {
    throw_errno("pipe");
  }
  Pipe pipe{FileDescriptor{fds[0]}, FileDescriptor{fds[1]}};
  set_close_on_exec(pipe.read_end);
  set_close_on_exec(pipe.write_end);
  return pipe;
}
