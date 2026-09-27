#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  char filename[64];
  ssize_t bytes_read;
  char buffer[64];
  char response[64];
  bytes_read = read(STDIN_FILENO, filename, sizeof(filename));
  if (bytes_read == -1) {
    return 1;
  }
  filename[bytes_read - 1] = '\0';
  int parent_to_child[2];
  int child_to_parent[2];
  if (pipe(parent_to_child) == -1) {
    return 1;
  }
  if (pipe(child_to_parent) == -1) {
    return 1;
  }
  pid_t pid = fork();
  if (pid == -1) {
    return 1;
  }
  if (pid == 0) {
    close(parent_to_child[1]);
    close(child_to_parent[0]);
    if (dup2(parent_to_child[0], STDIN_FILENO) == -1) {
      return 1;
    }
    if (dup2(child_to_parent[1], STDOUT_FILENO) == -1) {
      return 1;
    }
    close(parent_to_child[0]);
    close(child_to_parent[1]);
    char *args[] = {"./child", filename, NULL};
    execv("./child", args);
    return 1;
  }
  close(parent_to_child[0]);
  close(child_to_parent[1]);
  while (1) {
    bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer));
    if (bytes_read == -1) {
      return 1;
    }
    if (bytes_read == 0) {
      break;
    }
    if (write(parent_to_child[1], buffer, bytes_read) == -1) {
      return 1;
    }
    bytes_read = read(child_to_parent[0], response, sizeof(response));
    if (bytes_read == -1) {
      return 1;
    }
    if (bytes_read > 0 && response[0] == 's') {
      break;
    }
  }
  close(parent_to_child[1]);
  close(child_to_parent[0]);
  if (waitpid(pid, NULL, 0) == -1) {
    return 1;
  }
  return 0;
}