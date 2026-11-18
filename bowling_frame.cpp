#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	score3_ = 0; //added

	strike_ = false;
	spare_ = false;
	roll_one_ = false; // added, sets starting value to false because roll hasnt happened yet
	roll_two_ = false; // added
	roll_three_ = false; // added

	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

}

// fixed destructor so you can safely delete frames after each game in main
// dont forget to save next pointer before deleting current frame
Bowling_Frame::~Bowling_Frame() = default; 

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

int Bowling_Frame::score3()             { return score3_; }       // added score3() getter so you can read the third roll from main.cpp when printing frame 10

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

void Bowling_Frame::update_scores()
{
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

	if (!roll_one_)
	{
		score1_ = dist10(rng);
		roll_one_ = true;

		if(score1_ == 10) strike_ = true; 
	}
	else if ( !roll_two_ && (!strike_ || frame_num_ == 10)) 	// changed, if it is the 10th frame and you got a strike on the first roll you can roll again
	{                                                           // if not the normal logic applies for roll 2 where pins left is 10 - score1_
		int pins_remaining = strike_ ? 10 : 10 - score1_;
		std::uniform_int_distribution<std::mt19937::result_type>
			second_roll(0, pins_remaining);

		score2_ = second_roll(rng);
		roll_two_ = true;

		if ( !strike_ && score1_ + score2_ == 10) // added !strike so that a strike and a 0 for roll 1 and 2 isnt counted as a spare
			spare_ = true;
	}
	else if (frame_num_ == 10 && !roll_three_ && (strike_ || spare_)) // added, if you got a strike or spare in round 2
	{                                                                 // then you have 10 pins you could knock down in roll 3
		int pins_remaining = 10;                                      // if you got strike then some score2_ then for roll three you can get up to 10-score2_
		if (strike_ && score2_ < 10)
			pins_remaining = 10 - score2_;

		std::uniform_int_distribution<std::mt19937::result_type>
        	third_roll(0, pins_remaining);

    	score3_ = third_roll(rng);
    	roll_three_ = true;

	}

	else if (next_frame_) 	next_frame_->update_scores();

	frame_score_ = score1_ + score2_ + score3_;   // added score 3 so that it is counted when relevant

	// all below is added
	// startes from base score each time

	// frame 10 already keeps sum of its rolls (30 max)
	if (frame_num_ == 10 || next_frame_ == nullptr)
		return;

	Bowling_Frame* next = next_frame_;

	// add bonus to spare or first bonus to strike (spare 20 max)
	if ((strike_ || spare_) && next->roll_one_)
		frame_score_ += next->score1_;

	// add second bonus to strike (strike 30 max)
	// if next frame used 2 rolls, take second roll, else take value of next next frame first roll
	if (strike_)
	{
		if (next->roll_two_)
			frame_score_ += next->score2_;
		else if (next->strike_ && next->next_frame_ != nullptr && next->next_frame_->roll_one_)
			frame_score_ += next->next_frame_->score1_;

	}

}


