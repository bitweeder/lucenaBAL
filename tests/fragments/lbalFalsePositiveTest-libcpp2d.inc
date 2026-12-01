/*------------------------------------------------------------------------------

  Lucena Build Abstraction Library
  “lbalFalsePositiveTest-libcpp2d.inc”
  Copyright © 2026 Lucena
  All Rights Reserved

  This file is distributed under the University of Illinois Open Source
  License. See LICENSE.md for details.

  Soft false-positive probes for `LBAL_LIBCPP2D_*` tokens.

  SEEME
  None of these features were implemented by any library available when they
  were written, so every probe here comes from its paper and hasn’t been run;
  a failure may be a mistake in the probe rather than a false positive.

------------------------------------------------------------------------------*/

//	std
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>

#if LBAL_LIBCPP2D_ANY_VIEW || LBAL_LIBCPP2D_RANGES_SLICE
  #include <ranges>
#endif

#if LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING                                       \
    || LBAL_LIBCPP2D_BITOPS_PERMUTATIONS                                       \
    || LBAL_LIBCPP2D_CLMUL                                                     \
    || LBAL_LIBCPP2D_SIMD_BITOPS                                               \
    || LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING                               \
    || LBAL_LIBCPP2D_SIMD_CLMUL
  #include <bit>
#endif

#if LBAL_LIBCPP2D_CLMUL
  #include <numeric>
#endif

#if LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING
  #include <utility>
#endif

#if LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED
  #include <contracts>
#endif

#if LBAL_LIBCPP2D_EXPECTED_UEXPECTED
  #include <expected>
#endif

#if LBAL_LIBCPP2D_FORMAT_ERROR_CODE
  #include <format>
  #include <system_error>
#endif

#if LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES                                       \
    || LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION
  #include <hazard_pointer>
#endif

#if LBAL_LIBCPP2D_MDSPAN_COPY
  #include <algorithm>
  #include <mdspan>
#endif

#if LBAL_LIBCPP2D_OPTIONAL_GET
  #include <optional>
#endif

#if LBAL_LIBCPP2D_POINTER_TAG_PAIR
  #include <memory>
#endif

#if LBAL_LIBCPP2D_SIMD_BITOPS                                                  \
    || LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING                               \
    || LBAL_LIBCPP2D_SIMD_CLMUL                                                \
    || LBAL_LIBCPP2D_SIMD_IOTA
  #include <simd>
#endif

#if LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT
  #include <charconv>
  #include <format>
#endif

#if LBAL_LIBCPP2D_VIEW_INTERFACE
  #include <ranges>
  #include <stdexcept>
#endif

LBAL_FP_TEST(LIBCPP2D, ANY_VIEW) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_ANY_VIEW);
#if LBAL_LIBCPP2D_ANY_VIEW
  //	A type-erased view (P3411R7). Only the element type is given, since the
  //	other template parameters changed between revisions; the names are
  //	from P3411R6 and unverified.
  std::vector<int> v{1, 2, 3};
  std::ranges::any_view<int> view(std::views::all(v));
  int sum = 0;

  for (int x : view)
    sum += x;
  EXPECT_EQ(sum, 6);
#endif
}

LBAL_FP_TEST(LIBCPP2D, BITOPS_BETTER_SHIFTING) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING);
#if LBAL_LIBCPP2D_BITOPS_BETTER_SHIFTING
  //	Shifts by the full width or more are defined (P3793R2); the names are
  //	from the paper and unverified.
  EXPECT_EQ(std::shl(1u, 40), 0u);
  EXPECT_EQ(std::shr(0x80u, 4), 0x8u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, BITOPS_PERMUTATIONS) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_BITOPS_PERMUTATIONS);
#if LBAL_LIBCPP2D_BITOPS_PERMUTATIONS
  EXPECT_EQ(std::bit_reverse(std::uint8_t{1}), std::uint8_t{0x80});
  EXPECT_EQ(std::bit_compress(0b1010u, 0b1010u), 0b11u);
  EXPECT_EQ(std::bit_expand(0b11u, 0b1010u), 0b1010u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, CLMUL) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_CLMUL);
#if LBAL_LIBCPP2D_CLMUL
  //	Carry-less product (P3642R8): XOR replaces addition, so 3 * 3 is 5.
  //	The name is from P3642R7 and unverified.
  EXPECT_EQ(std::clmul(3u, 3u), 5u);
  EXPECT_EQ(std::clmul(0b1011u, 0b110u), 0b11'1010u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, CONSTANT_WRAPPER_REVERT_STRING) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING);
#if LBAL_LIBCPP2D_CONSTANT_WRAPPER_REVERT_STRING
  //	LBAL_FP_SMOKE: P4206R0 removes string support, and the rest of
  //	`constant_wrapper` is unaffected, so this can’t detect a false negative.
  EXPECT_EQ(std::cw<3>.value, 3);
#endif
}

LBAL_FP_TEST(LIBCPP2D, CONTRACTS_ALWAYS_ENFORCED) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED);
#if LBAL_LIBCPP2D_CONTRACTS_ALWAYS_ENFORCED
  //	SEEME
  //	P4451R2 wasn’t available when this was written, so this only checks
  //	the C++26 `<contracts>` types the always-enforced label builds on.
  //	LBAL_FP_SMOKE: it also passes with only P2900R14, so it can’t detect a
  //	false negative.
  EXPECT_NE(
      std::contracts::assertion_kind::pre, std::contracts::assertion_kind::post
  );
#endif
}

#if LBAL_LIBCPP2D_DESTROY_AT
namespace lbal_fp_libcpp2d {

struct Recorder {
  static inline int order[3] = {};
  static inline int count = 0;

  int id;

  explicit Recorder(int i)
    : id(i) { }

  ~Recorder() { order[count++] = id; }
};

union RecorderArray {
  Recorder items[3];

  RecorderArray() { }

  ~RecorderArray() { }
};

}  // namespace lbal_fp_libcpp2d
#endif

LBAL_FP_TEST(LIBCPP2D, DESTROY_AT) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_DESTROY_AT);
#if LBAL_LIBCPP2D_DESTROY_AT
  //	`destroy_at` on an array destroys its elements last to first
  //	(LWG3889); before, the order was first to last.
  using lbal_fp_libcpp2d::Recorder;
  lbal_fp_libcpp2d::RecorderArray storage;

  for (int i = 0; i < 3; ++i)
    std::construct_at(&storage.items[i], i);
  Recorder::count = 0;
  std::destroy_at(&storage.items);
  EXPECT_EQ(Recorder::order[0], 2);
  EXPECT_EQ(Recorder::order[2], 0);

  for (int i = 0; i < 3; ++i)
    std::construct_at(&storage.items[i], i);
  Recorder::count = 0;
  std::ranges::destroy_at(&storage.items);
  EXPECT_EQ(Recorder::order[0], 2);
  EXPECT_EQ(Recorder::order[2], 0);
#endif
}

LBAL_FP_TEST(LIBCPP2D, EXPECTED_UEXPECTED) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_EXPECTED_UEXPECTED);
#if LBAL_LIBCPP2D_EXPECTED_UEXPECTED
  //	LBAL_FP_SMOKE: it doesn’t isolate the paper’s changes, so it can’t detect
  //	a false negative.
  //	Smoke test; it doesn’t isolate the P3798R1 changes.
  std::expected<int, int> e = std::unexpected(2);

  EXPECT_EQ(e.error(), 2);
#endif
}

LBAL_FP_TEST(LIBCPP2D, FORMAT_ERROR_CODE) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_FORMAT_ERROR_CODE);
#if LBAL_LIBCPP2D_FORMAT_ERROR_CODE
  //	An `error_code` formats as its category’s name and its value
  //	(P3395R6).
  std::error_code ec(2, std::generic_category());

  EXPECT_EQ(std::format("{}", ec), "generic:2");
#endif
}

LBAL_FP_TEST(LIBCPP2D, HAZARD_POINTER_BATCHES) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES);
#if LBAL_LIBCPP2D_HAZARD_POINTER_BATCHES
  //	Batched creation (P3428R4); the spelling is from the paper and
  //	unverified.
  auto batch = std::make_hazard_pointer_batch<2>();

  EXPECT_EQ(batch.size(), 2u);
#endif
}

#if LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION
namespace lbal_fp_libcpp2d {

struct Retired : std::hazard_pointer_obj_base<Retired> {
  static inline int destroyed = 0;

  ~Retired() { ++destroyed; }
};

}  // namespace lbal_fp_libcpp2d
#endif

LBAL_FP_TEST(LIBCPP2D, HAZARD_POINTER_SYNCHRONOUS_RECLAMATION) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION);
#if LBAL_LIBCPP2D_HAZARD_POINTER_SYNCHRONOUS_RECLAMATION
  //	An object retired to a cohort is reclaimed by the time the cohort is
  //	destroyed (P3427R9).
  using lbal_fp_libcpp2d::Retired;

  Retired::destroyed = 0;
  {
    std::hazard_pointer_cohort cohort;

    (new Retired)->retire_to_cohort(cohort);
  }
  EXPECT_EQ(Retired::destroyed, 1);
  std::hazard_pointer_try_reclamation();
#endif
}

LBAL_FP_TEST(LIBCPP2D, MAP_LOOKUP) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_MAP_LOOKUP);
#if LBAL_LIBCPP2D_MAP_LOOKUP
  //	`get` returns an `optional` reference (P3091R6).
  std::map<int, int> m{{1, 10}};

  EXPECT_EQ(m.get(1).value(), 10);
  EXPECT_FALSE(m.get(2).has_value());
#endif
}

LBAL_FP_TEST(LIBCPP2D, MDSPAN_COPY) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_MDSPAN_COPY);
#if LBAL_LIBCPP2D_MDSPAN_COPY
  //	The spelling is from P3242R4 and unverified.
  int from[4] = {1, 2, 3, 4};
  int to[4] = {};
  std::mdspan src(from, 2, 2);
  std::mdspan dst(to, 2, 2);

  std::copy(src, dst);
  EXPECT_EQ(to[3], 4);
#endif
}

LBAL_FP_TEST(LIBCPP2D, OPTIONAL_GET) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_OPTIONAL_GET);
#if LBAL_LIBCPP2D_OPTIONAL_GET
  //	A pointer to the contained value, or null (P4189R0). The paper’s
  //	title says `get()`, but R0’s wording names it `get_ptr`; unverified.
  std::optional<int> value(3);
  std::optional<int> empty;

  ASSERT_NE(value.get_ptr(), nullptr);
  EXPECT_EQ(*value.get_ptr(), 3);
  EXPECT_EQ(empty.get_ptr(), nullptr);
#endif
}

LBAL_FP_TEST(LIBCPP2D, POINTER_TAG_PAIR) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_POINTER_TAG_PAIR);
#if LBAL_LIBCPP2D_POINTER_TAG_PAIR
  alignas(8) int x = 0;
  std::pointer_tag_pair<int, unsigned, 2> p(&x, 3u);

  EXPECT_EQ(p.pointer(), &x);
  EXPECT_EQ(p.tag(), 3u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, RANGES_SLICE) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_RANGES_SLICE);
#if LBAL_LIBCPP2D_RANGES_SLICE
  //	`views::slice` takes begin and end indices, clamped to the range
  //	(P3216R6); from P3216R5 and unverified.
  std::vector<int> v{1, 2, 3, 4, 5};
  std::vector<int> middle;

  for (int x : v | std::views::slice(1, 3))
    middle.push_back(x);
  EXPECT_EQ(middle, (std::vector<int>{2, 3}));
#endif
}

LBAL_FP_TEST(LIBCPP2D, SIMD_BITOPS) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_SIMD_BITOPS);
#if LBAL_LIBCPP2D_SIMD_BITOPS
  std::simd::vec<std::uint8_t, 4> v(std::uint8_t{1});

  EXPECT_EQ(std::bit_reverse(v)[0], std::uint8_t{0x80});
#endif
}

LBAL_FP_TEST(LIBCPP2D, SIMD_BITOPS_BETTER_SHIFTING) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING);
#if LBAL_LIBCPP2D_SIMD_BITOPS_BETTER_SHIFTING
  //	The names are from P3793R2 and unverified.
  std::simd::vec<unsigned, 4> v(1u);

  EXPECT_EQ(std::shl(v, 40)[0], 0u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, SIMD_CLMUL) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_SIMD_CLMUL);
#if LBAL_LIBCPP2D_SIMD_CLMUL
  //	The `std::simd` overload of `clmul` (P3642R8); from P3642R7 and
  //	unverified.
  std::simd::vec<unsigned, 4> v(3u);

  EXPECT_EQ(std::clmul(v, v)[0], 5u);
#endif
}

LBAL_FP_TEST(LIBCPP2D, SIMD_IOTA) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_SIMD_IOTA);
#if LBAL_LIBCPP2D_SIMD_IOTA
  //	SEEME
  //	The spelling is from P3319R6 and unverified.
  auto v = std::simd::iota<std::simd::vec<int, 4>>;

  EXPECT_EQ(v[2], 2);
#endif
}

LBAL_FP_TEST(LIBCPP2D, THREAD_ATTRIBUTES) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_THREAD_ATTRIBUTES);
#if LBAL_LIBCPP2D_THREAD_ATTRIBUTES
  //	Attributes are hints, so only check the thread runs (P2019R9).
  bool ran = false;
  std::jthread t(
      std::thread::name_hint("lbal"),
      std::thread::stack_size_hint(1 << 20),
      [&] {
        ran = true;
      }
  );

  t.join();
  EXPECT_TRUE(ran);
#endif
}

LBAL_FP_TEST(LIBCPP2D, TO_CHARS_FIX_FLOAT) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT);
#if LBAL_LIBCPP2D_TO_CHARS_FIX_FLOAT
  //	The default representation prefers fixed notation when it is no longer
  //	(P3505R4); the expected text is from the paper and unverified.
  EXPECT_EQ(std::format("{}", 100000.0), "100000");
#endif
}

LBAL_FP_TEST(LIBCPP2D, VIEW_INTERFACE) {
  LBAL_FP_REQUIRE(LBAL_LIBCPP2D_VIEW_INTERFACE);
#if LBAL_LIBCPP2D_VIEW_INTERFACE
  auto view = std::views::iota(0, 3);

  EXPECT_EQ(view.at(2), 2);
  #if LBAL_CPP03_EXCEPTIONS
  EXPECT_THROW((void)view.at(3), std::out_of_range);
  #endif
#endif
}
