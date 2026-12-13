#include "spellcheck.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  /* TODO: Implement this method */
  // 1. find whitespace token
  auto iter_space = find_all(source.begin(),source.end(),[](unsigned char ch){
      return std::isspace(ch);
  });

  // 2. Generate token for each pair of consecutive space character
  Corpus tokens;
  std::transform(iter_space.begin(),iter_space.end()-1,iter_space.begin()+1,
                 std::inserter(tokens, tokens.end()) , [&](auto it1, auto it2){
                      return Token{source, it1, it2};
                  });
  // 3. get rid of empty
  std::erase_if(tokens, [](const auto& token) { return token.content.empty(); });
  return tokens;
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  // 1. skip correct word
  auto view = source | std::ranges::views::filter([&](const auto& token){
    return !dictionary.contains(token.content);
  }) | std::ranges::views::transform([&](const auto& token) { //from Corpus view to Mispelling view
      auto view = dictionary | std::ranges::views::filter([&](const auto& word){ return (levenshtein(token.content, word)==1); });
      std::set<std::string> suggestions(view.begin(),view.end());
      return Misspelling {token, suggestions};
  }) | std::ranges::views::filter([] (const auto& mispel){
    return !mispel.suggestions.empty();
  });
  std::set<Misspelling> mispel_set(view.begin(),view.end());

  return mispel_set;
};

/* Helper methods */

#include "utils.cpp"