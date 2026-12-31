#include "MiniTest.h"
#include "Settings.h"

// --- Cycle 13: difficulty and board size ---

TEST(harder_games_start_faster_and_have_more_obstacles) {
	const BoardSize board = BoardSize::Small;
	CHECK(info(Difficulty::Easy).startSpeed < info(Difficulty::Normal).startSpeed);
	CHECK(info(Difficulty::Normal).startSpeed < info(Difficulty::Hard).startSpeed);
	CHECK(obstacleCount({Difficulty::Easy, board}) == 0);
	CHECK(obstacleCount({Difficulty::Normal, board}) == 6);
	CHECK(obstacleCount({Difficulty::Hard, board}) == 12);
}

TEST(obstacles_scale_with_the_board) {
	CHECK(obstacleCount({Difficulty::Hard, BoardSize::Medium}) == 24);
	CHECK(obstacleCount({Difficulty::Hard, BoardSize::Large}) == 40);
}

TEST(board_sizes_grow) {
	CHECK(info(BoardSize::Small).width == 20 && info(BoardSize::Small).height == 15);
	CHECK(info(BoardSize::Medium).width == 30 && info(BoardSize::Medium).height == 20);
	CHECK(info(BoardSize::Large).width == 40 && info(BoardSize::Large).height == 25);
}
