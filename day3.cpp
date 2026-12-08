#include <iostream>
#include <set>

std::set<std::pair<size_t, size_t>> trees;
size_t N;

int
main ()
{
  {
    char c;
    size_t x{ 0 }, y{ 0 };

    while ((c = std::getchar ()) != EOF)
      {
        do
          {
            if (c == '#')
              {
                trees.emplace (std::pair{ x, y });
              }
            y++;
          }
        while ((c = std::getchar ()) != '\n' && c != EOF);
        y = 0;
        x++;
      }

    N = x;
  }
  std::cout << N << std::endl;

  size_t total{0};

  while (!trees.empty())
  {
    auto it = trees.begin();
    auto [x,y] = *it;

    // std::cout << "Test: " << x << y << std::endl;

    for (size_t diag{1}; diag < N; ++diag)
    {
        for (int i{0}; i <= diag; ++i)
        {
            for (int j{0}; j <= diag; ++j)
            {
                if (i + j == diag)
                {
                    // std::cout << i << j << std::endl;
                    if (trees.contains({x + i, y + j}) && trees.contains({x + j, y - i}) && trees.contains({x + i + j, y - i + j}))
                    {
                        total++;
                    }
                }
            }
        }

        // std::cout << std::endl;
    }

    trees.erase(it);
  }

  std::cout << total << std::endl;
}