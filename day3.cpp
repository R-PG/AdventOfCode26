#include <iostream>
#include <unordered_set>
#include <vector>
#include <unordered_map>

struct PairHash {
    template <class A, class B>
    std::size_t operator()(const std::pair<A, B>& p) const {
        std::size_t seed = std::hash<A>{}(p.first);
        // boost::hash_combine-style mixing
        seed ^= std::hash<B>{}(p.second) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
};

using coord = std::pair<size_t, size_t>;

int sqr_dist(coord a, coord b)
{
    return (a.first - b.first) * (a.first - b.first) +  (a.second - b.second) * (a.second - b.second);
}

using trees_t = std::unordered_set<coord, PairHash>;
trees_t trees;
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

  while (!trees.empty())
  {
    auto it_a = trees.begin();
    std::unordered_map<size_t, std::vector<std::pair<trees_t::const_iterator, trees_t::const_iterator>>> distances;
    for (auto it_b{std::next(it_a)}; it_b != trees.end(); ++it_b)
    {
        distances[sqr_dist(*it_a, *it_b)].emplace_back(it_a, it_b);
    }

    std::cout << "x:" << it_a->first << " y:" << it_a->second << std::endl;

    for (auto& [dist, matches] : distances)
    {
        if (matches.size() >= 2)
        {
            std::cout << dist << ":" << matches.size() << std::endl;
        }
        // for (auto it_c{matches.begin()}; it_a != trees.end(); ++it_a)
        // {
        //     std::unordered_map<size_t, std::vector<std::pair<trees_t::const_iterator, trees_t::const_iterator>>> distances;
        //     for (auto it_b{std::next(it_a)}; it_b != trees.end(); ++it_b)
        //     {
        //         distances[sqr_dist(*it_a, *it_b)].emplace_back(it_a, it_b);
        //     }

        //     for (auto& [dist, matches] : distances)
        //     {
                
        //     }
        // }
    }

    trees.erase(it_a);
  }

  std::cout << total << std::endl;
}