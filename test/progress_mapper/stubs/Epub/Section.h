#pragma once

#include <Epub.h>
#include <GfxRenderer.h>

#include <memory>

struct Section {
  std::optional<uint16_t> count;
  Section(const std::shared_ptr<Epub>& book, int i, GfxRenderer&) : count(i == 1 ? book->cachedPages : std::nullopt) {}
  auto getCachedPageCount() const { return count; }
  std::optional<uint16_t> getPageForListItemIndex(int) const { return {}; }
  std::optional<uint16_t> getPageForAnchor(const std::string&) const { return {}; }
  std::optional<uint16_t> getPageForParagraphIndex(int) const { return {}; }
};
