#include <fmt/core.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string USAGE = "USAGE: todo [n | t | u | d | ?] [desc | index]";

struct Task {
  string desc;
  int completed;

  void print_task() {
    char ident;
    switch (this->completed) {
    case (0):
      ident = ' ';
      break;
    case (1):
      ident = 'X';
      break;
    case (2):
      ident = '~';
      break;
    default:
      ident = '-';
      break;
    }

    cout << '[' << ident << ']' << ' ' << this->desc << endl;
  }
};

struct TaskInterface {
  string path;
  int task_count;
  vector<Task> tasks;

  void close_interface() {
    ofstream file("./list");

    if (file.is_open()) {
      for (Task task : this->tasks) {
        string line = fmt::format("{} {}", task.completed, task.desc);
        file << line << endl;
      }

      file.close();
    }
  }

  void print_all_tasks() {
    int count = 0;
    cout << "Task count: " << this->task_count << endl;
    for (Task task : this->tasks) {
      cout << count++ << ". ";
      task.print_task();
    }
  }

  static TaskInterface init_interface() {
    ifstream file("./list");
    string line;
    int lineCount = 0;

    vector<Task> tasks;

    if (file.is_open()) {
      string line;
      while (getline(file, line)) {
        tasks.push_back(Task{line.substr(2), stoi(line.substr(0, 1))});
        lineCount++;
      }
    }

    file.close();
    return TaskInterface{"./list", lineCount, tasks};
  }
};

int main(int argc, char *argv[]) {

  if (argc == 2) {
    cout << USAGE << endl;
    if (!strcmp(argv[1], "?")) {
      return 0;
    }
    return 1;
  }

  TaskInterface interface = TaskInterface::init_interface();
  if (argc == 1) {
    interface.print_all_tasks();
  }

  if (argc == 3) {
    char op = argv[1][0];
    if (op == 'n') {
      string desc = argv[2];
      interface.tasks.push_back(Task{desc, 0});
      interface.task_count++;
    } else {
      int idx = stoi(argv[2]);
      if (idx > interface.task_count - 1) {
        cout << "Invalid index\n" << USAGE << endl;
        return 1;
      }
      switch (op) {
      case ('t'):
        interface.tasks.at(idx).completed = 1;
        break;
      case ('u'):
        interface.tasks.at(idx).completed = 0;
        break;
      case ('d'):
        interface.tasks.erase(interface.tasks.begin() + idx);
        interface.task_count--;
        break;
      default:
        cout << USAGE << endl;
      }
    }
    interface.print_all_tasks();
  }
  interface.close_interface();
  return 0;
}
