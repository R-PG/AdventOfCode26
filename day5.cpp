#include <algorithm>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>

int
append (const int &a, const int &b)
{
  return a * 10 + b;
}

int
multiply (const int &a, const int &b)
{
  return a * b;
}

int
divide (const int &a, const int &b)
{
  return a / b;
}

int
replace (const int &a, const int &b, const int &c)
{
  std::string n{ std::to_string (a) };
  size_t pos{ 0 };
  for (; (pos = n.find (b + '0', pos)) != std::string::npos; ++pos)
    {
      n[pos] = c + '0';
    }
  return std::stoi (n);
}

int
oct (const int &a)
{
  int val{ a }, res{ val % 8 }, count{ 10 };
  val -= res;
  while (val > 7)
    {
      val /= 8;
      res += count * (val % 8);
      count *= 10;
    }
  return res;
}

int
bksp (const int &a)
{
  return a / 10;
}

std::unordered_set<int> values;
std::vector<std::function<int (const int &)>> operations;

void
develop_op (std::vector<int> path)
{
  for (int i{ 0 }; i < operations.size (); ++i)
    {
      int new_val = operations[i](path.back ());
      if (new_val < 10000 && std::ranges::find (path, new_val) == path.end ())
        {
          auto [_, inserted] = values.emplace (new_val);
          if (inserted)
            {
              path.push_back (new_val);
              develop_op (path);
              path.pop_back ();
            }
        }
    }
}

int
main ()
{
  std::string line;
  std::getline (std::cin, line);

  size_t start{ 0 }, end{ 0 };
  while ((start = line.find ('[', end)) != std::string::npos)
    {
      end = line.find (']', start);
      std::string button = line.substr (start + 1, end - start - 1);

      std::smatch m;

      if (not button.compare ("oct"))
        {
          operations.emplace_back (&oct);
        }
      else if (not button.compare ("bksp"))
        {
          operations.emplace_back (&bksp);
        }
      else if (std::regex_match (button, m, std::regex{ R"((\d))" }))
        {
          int b = std::stoi (m[1].str ());
          operations.emplace_back ([b] (const int &a)
                                     { return append (a, b); });
        }
      else if (std::regex_match (button, m, std::regex{ R"(\*(\d))" }))
        {
          int b = std::stoi (m[1].str ());
          operations.emplace_back ([b] (const int &a)
                                     { return multiply (a, b); });
        }
      else if (std::regex_match (button, m, std::regex{ R"(\/(\d))" }))
        {
          int b = std::stoi (m[1].str ());
          operations.emplace_back ([b] (const int &a)
                                     { return divide (a, b); });
        }
      else if (std::regex_match (button, m, std::regex{ R"((\d)->(\d))" }))
        {
          int b = std::stoi (m[1].str ());
          int c = std::stoi (m[2].str ());
          operations.emplace_back ([b, c] (const int &a)
                                     { return replace (a, b, c); });
        }
    }

  develop_op ({ 0 });

  int res{ 0 };

  for (auto value : values)
    {
      res += value;
    }

  std::cout << res << std::endl;
}