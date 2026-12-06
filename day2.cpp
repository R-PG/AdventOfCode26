#include <algorithm>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

std::vector<int> program;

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

int
main ()
{
  program.emplace_back (get_color_index ('r'));
  {
    std::string line;
    std::getline (std::cin, line);
    char color;
    std::istringstream iss (line);
    while (iss >> color)
      {
        program.emplace_back (get_color_index (color));
      }
  }
  std::adjacent_difference (program.begin (), program.end (),
                            program.begin ());
  std::cout << std::transform_reduce (
      program.begin () + 1, program.end (), 0, std::plus{},
      [] (const int &index) { return (index > 0) ? index : index + 6; })
            << std::endl;
}