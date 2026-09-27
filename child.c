#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int is_prime(int num) {
  if (num < 2) {
    return 0;
  }
  for (int i = 2; i * i <= num; i++) {
    if (num % i == 0) {
      return 0;
    }
  }
  return 1;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    return 1;
  }
  char buffer[64];
  ssize_t bytes_read;
  while (1) {
    bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer));
    if (bytes_read == -1) {
      close(fd);
      return 1;
    }
    if (bytes_read == 0) {
      close(fd);
      return 0;
    }
    buffer[bytes_read - 1] = '\0';
    int num = (int)strtol(buffer, NULL, 10);
    if (num < 0) {
      write(STDOUT_FILENO, "stop\n", 5);
      close(fd);
      return 0;
    }
    if (is_prime(num)) {
      write(STDOUT_FILENO, "stop\n", 5);
      close(fd);
      return 0;
    }
    if (num > 1) {
      write(fd, buffer, bytes_read - 1);
      write(fd, "\n", 1);
      write(STDOUT_FILENO, "continue\n", 9);
    }
  }
}
