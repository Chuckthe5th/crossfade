#include <gtest/gtest.h>

#include <fstream>
#include <iterator>

#include "ChapterXPathResolver.h"
#include "ProgressMapper.h"

// Upload-side helpers are outside the scope of these download tests.
std::string ChapterXPathResolver::findXPathForParagraph(const std::shared_ptr<Epub>&, int, uint16_t) { return {}; }
std::string ChapterXPathResolver::findXPathForProgress(const std::shared_ptr<Epub>&, int, float) { return {}; }

namespace {
class ProgressMapperTest : public testing::Test {
 protected:
  std::shared_ptr<Epub> book = std::make_shared<Epub>();
  GfxRenderer renderer;
  SavedProgressPosition pos{"/body/DocFragment[2]/body/p[2]/text().12", 0.5f};

  void SetUp() override {
    std::ifstream input(book->getSpineItem(1).href);
    ASSERT_TRUE(input);
    book->chapter.assign(std::istreambuf_iterator<char>(input), {});
    ASSERT_FALSE(book->chapter.empty());
  }
};

TEST_F(ProgressMapperTest, MissingLayoutKeepsChapterAndDefersJump) {
  const auto cold = ProgressMapper::toCrossPoint(book, pos, renderer);
  EXPECT_EQ(cold.spineIndex, 1);
  ASSERT_TRUE(cold.deferredSpineProgress);
  EXPECT_GT(*cold.deferredSpineProgress, 0.0f);
  EXPECT_LT(*cold.deferredSpineProgress, 1.0f);
  EXPECT_TRUE(cold.hasParagraphIndex);

  book->cachedPages = 25;
  const auto warm = ProgressMapper::toCrossPoint(book, pos, renderer);
  EXPECT_EQ(warm.spineIndex, cold.spineIndex);
  EXPECT_NEAR(warm.pageNumber, *cold.deferredSpineProgress * 24, 0.5f);
  EXPECT_FALSE(warm.deferredSpineProgress);
}

TEST_F(ProgressMapperTest, SinglePageEstimateDoesNotSkipChapter) {
  const auto mapped = ProgressMapper::toCrossPoint(book, pos, renderer, 0, 1);
  EXPECT_EQ(mapped.spineIndex, 1);
}

TEST_F(ProgressMapperTest, ConfirmedSinglePageKeepsExistingAdvance) {
  book->cachedPages = 1;
  EXPECT_EQ(ProgressMapper::toCrossPoint(book, pos, renderer).spineIndex, 2);
}

TEST_F(ProgressMapperTest, ChapterStartNeedsNoDeferredJump) {
  const auto mapped = ProgressMapper::toCrossPoint(book, {"", 0.0f}, renderer);
  EXPECT_EQ(mapped.spineIndex, 0);
  EXPECT_FALSE(mapped.deferredSpineProgress);
}
}  // namespace
