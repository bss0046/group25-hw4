#include "bowling_frame.h"
#include <random>

// include iostream so I can send test messages to make sure that the
// destructor is actually doing stuff automatically like I think it is,
// Otherwise all the test runs I've been doing have been building up towards
// memory leak problems.
//#include <iostream>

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

/*
// alternate destructor for testing purposes (unfinished);
//	do not include this in the final version
Bowling_Frame::~Bowling_Frame() 
{ 
	delete 
	std::cout << "Destructor called" << std::endl; 
}
*/


Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

int Bowling_Frame::score3()             { return score3_; }       // added score3() getter so you can read the third roll from main.cpp when printing frame 10
bool Bowling_Frame::roll3()				{ return roll_three_; }   // added roll3() getter so you can read whether or not roll 3 actually happened from main.cpp when printing frame 10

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

/* IMPORTANT - Calling update_scores on the first frame object in a linked list
				of frames will cause the score of the last frame object in the 
				linked list to be updated if updating it is possible.			*/

void Bowling_Frame::update_scores()
{
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

	// If roll one hasn't happened yet, do that now
	if (!roll_one_)
	{
		score1_ = dist10(rng);	// set the score to be a random number in the distribution defined above
		roll_one_ = true;		// roll one has now happened, update this variable so we can move on to roll two

		// If the score of roll one is a strike, update variable to reflect this so code can respond
		//	accordingly later on
		if(score1_ == 10) strike_ = true; 
	}
	
	// This is only reachable if roll one has already happened this frame
	// If roll two has not happened yet and roll one this frame was not a strike,
	//	or if roll two has not happened yet and the current frame is frame 10,
	//	then simulate roll two
	else if ( !roll_two_ && (!strike_ || frame_num_ == 10)) 	// changed, if it is the 10th frame and you got a strike on the first roll you can roll again
	{                                                           // if not the normal logic applies for roll 2 where pins left is 10 - score1_
		
		// determine how many pins remain after roll one,
		//	update the random number generation for pins to be knocked down in roll two
		int pins_remaining = strike_ ? 10 : 10 - score1_;
		std::uniform_int_distribution<std::mt19937::result_type>
			second_roll(0, pins_remaining);

		score2_ = second_roll(rng); 	// set the score to be a random number in the distribution defined above (within the remaining number of pins)
		roll_two_ = true;				// roll two has now happened, update the variable so the code can move on

		// If the result of this frame is a spare, update variables to reflect this.
		if ( !strike_ && score1_ + score2_ == 10) // added !strike so that a strike and a 0 for roll 1 and 2 isnt counted as a spare
			spare_ = true;
	}

	// simulate roll three if the following conditions are met:
	//		The current frame is frame 10
	//		roll three has not yet happened
	//		Either a strike or a spare has happened in this frame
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


	// this point in the method is only reachable if all rolls in the frame have happened already

	// if the next frame exists, then update the scores for the next frame
	else if (next_frame_) 	next_frame_->update_scores(); // this was here by default

	// set the total score for this frame equal to the scores of all the individual rolls
	frame_score_ = score1_ + score2_ + score3_;   // added score 3 so that it is counted when relevant

	// all below is added
	// startes from base score each time

	// frame 10 already keeps sum of its rolls (30 max)
	//		if the current frame is frame 10, or the next frame does not exist, stop here.
	if (frame_num_ == 10 || next_frame_ == nullptr)
		return;

	// create a new pointer that points to the next frame;
	// this point in the method can only be reached if the next frame exists
	Bowling_Frame* next = next_frame_;

	// add bonus to spare or first bonus to strike (spare 20 max)
	//		If the current frame involved a strike or a spare,
	//		and the first roll of the next frame has happened,
	//		then add the first roll score of the next frame to the total score of this frame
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


