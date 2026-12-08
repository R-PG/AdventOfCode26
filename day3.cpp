#include <iostream>
#include <unordered_set>

struct PairHash {
    template <class A, class B>
    std::size_t operator()(const std::pair<A, B>& p) const {
        std::size_t seed = std::hash<A>{}(p.first);
        // boost::hash_combine-style mixing
        seed ^= std::hash<B>{}(p.second) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
};

std::unordered_set<std::pair<size_t, size_t>, PairHash> trees;
size_t N;

size_t count_squares(size_t x, size_t y)
{
    size_t x1{x - 1}, y1{y - 1}, squares{0};
    for (; x1 < N && y1 < N; --x1, --y1)
    {
        if (trees.contains({x1,y1}) && trees.contains({x1,y}) && trees.contains({x,y1}))
        {
            squares++;
        }
    }
    return squares;
}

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

  for (auto& [x, y] : trees)
  {
    total += count_squares(x, y);
  }

  std::cout << total << std::endl;
}