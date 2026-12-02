/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Example "smoke test" (can be deleted)
TEST(WerdTest, smoke_test) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

//=========================================
// boundary tests for distance
//=========================================

TEST(WerdTest, empty_input_match) {
  Werd game("");
  ASSERT_TRUE(game.guess(""));
}

// ==========================================
// distance() Circumstances
// ==========================================

TEST(WerdTest, matched_string_distance) {
  Werd game("apple");
  ASSERT_EQ(game.distance("apple"), 0);
}

TEST(WerdTest, one_char_off) {
  Werd game("apple");
  ASSERT_EQ(game.distance("apply"), 1);
}

TEST(WerdTest, same_quant_diff_chars) {
  Werd game("abc");
  ASSERT_EQ(game.distance("xyz"), 3);
}

TEST(WerdTest, case_sensitive_diff) {
  Werd game("Apple");
  ASSERT_EQ(game.distance("apple"), 1);
}

TEST(WerdTest, shorter_than_secret_diff) {
  Werd game("apple");
  ASSERT_EQ(game.distance("app"), 5);
}

TEST(WerdTest, longer_than_secret_diff) {
  Werd game("apple");
  ASSERT_EQ(game.distance("apples"), 5);
}

TEST(WerdTest, way_longer_than_secret_diff) {
  Werd game("apple");
  ASSERT_EQ(game.distance("applesauce_extra_long"), 5);
}

TEST(WerdTest, empty_secret_nonempty_guess) {
  Werd game("");
  ASSERT_EQ(game.distance("anything"), 0);
}

// ==========================================
// guess() & Locking Circumstances
// ==========================================

TEST(WerdTest, diff_case) {
  Werd game("apple");
  ASSERT_FALSE(game.guess("APPLE"));
}

TEST(WerdTest, wrong_guess_false) {
  Werd game("apple");
  ASSERT_FALSE(game.guess("apply"));
}

TEST(WerdTest, test_off_by_one) {
  Werd game("apple");
  game.guess("apply");
  ASSERT_TRUE(game.guess("apple"));
}

TEST(WerdTest, test_off_by_two) {
  Werd game("apple");
  game.guess("app");
  ASSERT_TRUE(game.guess("apple"));
}

TEST(WerdTest, test_off_by_three) {
  Werd game("apple");
  game.guess("ap");//guess 1
  ASSERT_TRUE(game.guess("apple"));//guess 2, correct
}

TEST(WerdTest, two_wrong_then_right) {
  Werd game("apple");
  game.guess("apply");//guess 1
  game.guess("applz");//guess 2
  ASSERT_TRUE(game.guess("apple"));//guess 3, correct
}

TEST(WerdTest, three_wrong_lock_out) {
  Werd game("xyz");
  game.guess("apply");//guess 1
  game.guess("applz");//guess 2
  game.guess("apple");//guess3
  ASSERT_FALSE(game.guess("apple"));
}

//=============================
//guess() functionality
//=============================

TEST(WerdTest, one_guess_guess_longer_than_secret){
  Werd game("");
  game.guess("apple");
  ASSERT_EQ(game.guesses(), 1);
} //does not perform as expected
 

TEST(WerdTest, more_guesses_give) {
  Werd game("longword");
  game.guess("apple");
  game.guess("longworl");
  ASSERT_EQ(game.guesses(), 1);
}
