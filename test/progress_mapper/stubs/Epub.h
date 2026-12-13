#pragma once

#include <cstdint>
#include <optional>
#include <string>

struct Print {
  virtual size_t write(uint8_t) = 0;
  virtual size_t write(const uint8_t*, size_t) = 0;
};

// Three equal-sized spine items let tests vary pagination independently of the XPath.
struct Epub {
  std::optional<uint16_t> cachedPages;
  std::string chapter;

  struct Item {
    std::string href;
  };
  Item getSpineItem(int i) const { return {i == 1 ? "OEBPS/chapter2.xhtml" : ""}; }
  int getSpineItemsCount() const { return 3; }
  size_t getBookSize() const { return 3 * chapter.size(); }
  size_t getCumulativeSpineItemSize(int i) const { return (i + 1) * chapter.size(); }
  bool readItemContentsToStream(const std::string&, Print& out, size_t) const {
    return out.write(reinterpret_cast<const uint8_t*>(chapter.data()), chapter.size()) == chapter.size();
  }
  float calculateProgress(int i, float f) const { return (i + f) / 3; }
  bool getItemSize(const std::string&, size_t* size) const {
    *size = chapter.size();
    return true;
  }
};
