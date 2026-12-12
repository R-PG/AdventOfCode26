#include <iostream>
#include <ranges>
#include <string>
#include <vector>

size_t
compare_str (std::string a, std::string b, size_t pos)
{
  for (size_t start{ 0 }; start < a.size () && pos + start < b.size ();
       ++start)
    {
      if (pos + start < b.size () && a[start] != b[pos + start]
          && b[(pos + start) % b.size ()] != '?')
        {
          return start;
        }
    }
  return std::string::npos;
}

int
main ()
{
  std::string line;
  size_t res;
  while (std::getline (std::cin, line))
    {
      while (line[0] == '?')
        {
          line.erase (0, 1);
        }
      if (line.size () > 0)
        {
          size_t length{ 1 };
          std::string sequence (length, '?');
          bool found{ false };
          while (!found)
            {
              size_t start{ 0 }, distintc{ 0 };
              while (start < line.size ()
                     && (distintc = compare_str (sequence, line, start))
                            == std::string::npos)
                {
                  start += length;
                }

              if (distintc != std::string::npos)
                {
                  if (sequence[distintc] == '?')
                    {
                      sequence[distintc] = line[start + distintc];
                    }
                  else
                    {
                      length++;
                      sequence = std::string (length, '?');
                    }
                }
              else
                {
                  found = true;
                  res += length;
                }
            }
        }
        else
        {
            res++;
        }
    }
  std::cout << res << std::endl;
}