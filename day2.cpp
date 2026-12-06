#include <iostream>
#include <sstream>
#include <string>
#include <map>

std::map<int,int> program;

int
get_color_index (char c)
{
  switch (c)
    {
    case 'r':
      return 0;
      break;

    case 'o':
      return 1;
      break;

    case 'y':
      return 2;
      break;

    case 'g':
      return 3;
      break;

    case 'b':
      return 4;
      break;

    case 'v':
      return 5;
      break;

    default:
      return -1;
      break;
    }
};

inline int modulo(int a, int b)
{
    return ((a % b) + b) % b;
}

int
main ()
{
  {
    std::string line;
    std::getline (std::cin, line);
    char color;
    std::istringstream iss (line);
    while (iss >> color)
      {
        program[get_color_index (color)]++;
      }
  }

  int result{0}, prev{0}, next{0};

  do
  {
    if (program[next])
    {
        int dist = next - prev;
        result += (dist > 0) ? dist : dist + 6; 
        result += 6 * (program[next] - 1);
        prev = next;
    }
    next = modulo(next - 1, 6);
  } while (next > 0);
  
  std::cout << result << std::endl;
}