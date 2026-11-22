#include <iostream>
#include "bowling_frame.h"
#include <random>

// notes for partner; feel free to delete these when done:
// the big steps for you are to link all ten frames for each player and number them 1 through 10. The fill-roll logic checks frame_num_ == 10
// call update_scores() on that player’s first frame 21 times. Each call advances one actual roll and updates earlier frames as the call returns. Calls after the game finishes leave the scores unchanged. Starting each call at the head ensures earlier strike and spare bonuses get updated.
// sum frame_score() across all ten frames for the game total. Each frame score already includes its bonuses. If printing individual rolls, a tenth-frame score3() of 0 can mean either a gutter ball or an unearned third roll. Use strike() || spare() to decide whether to print it after the game is complete.
// save the next pointer before deleting each frame. The default destructor lets main.cpp delete the frames individually.

// Structure of the code:
//		There is an array whose size is equal to the number of players.
//		For each player, each frame is stored as a pointer object.
//		The pointer objects that represent each frame are designed to be nodes in a linked list.
//		The set of all frames for a single player is stored as a linked list of 10 nodes, where
//			each node holds the data for a single frame of the game.
//		The array holds the first frame for each player; this first frame held by the array is the
//			head node for the corresponding player's linked list of all frames for that game.
//			
//		To reach a the score for a known player at a known frame do the following:
//			Go to that player's position in the array. This is the base of the player's linked list.
//			If the target frame is not the first frame, move forward in the list until you reach
//				the target frame.
//			Within the target frame, the score from each roll is stored in the object's fields.

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

// function that, given the first frame of a player's frame linked list,
//	gives the total score of that player in the game represented by that linked list
//  
//	This function will need to be called for each player, represented by each position
//	in the first_frame array.
int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame; // temporary pointer to refer to the 'current' frame being examined
	int game_total = 0; 				// total game score for this player is initially 0
	int temp_total = 0;
	
	// While the current linked list object (frame) is not null,
	// get information from the object fields of this frame.
	while(temp)
	{
		game_total += temp->frame_score();	// add the score from this frame to the total score
		temp = temp->next_frame();			// move to the next frame;
											// if the next frame is null, then this loop will terminate on the next iteration
	}
	return game_total;	// return this player's total score from this game.
}

int main(int argc, char *argv[])
{

	/* ARGUMENT VERIFICATION */
	/* The code should recieve one command line argument
		(in addition to the argument that is './a.out'),
		Here, ensure that the correct type and number of 
		command line arguments are given.					*/

	// Check that the right number of arguments was given.

	// Check that the command line argument given is of the right type (that is, int)


	
	/* CREATE THE PLAYER ARRAY */
	/* create an array of frame objects, of length equal to the number of players
		(that is, the number given by the command line arguement);
		this array will serve as a container for the head nodes of each player's
		linked list of frames. 														*/

	// create an array of Bowling_Frame pointers of the appropriate length


	

	// presumably, that which was here by default, which is below,
	// is only test code.
	// I don't see any other scenario where the default code makes any sense.

	//make frames
	Bowling_Frame * f1 = new Bowling_Frame(1);
	Bowling_Frame * f2 = new Bowling_Frame(2);
	Bowling_Frame * f3 = new Bowling_Frame(3);

	//link frames together
	f1->next_frame(f2);

	f2->next_frame(f3);
	f2->prev_frame(f1);

	f3->prev_frame(f2);	

	//set frame scores	
	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 Total: " << current_game_total(f1) << endl;

	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 and 2 Total: " << current_game_total(f1) << endl;


	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1,2,and 3 Total: " << current_game_total(f1) << endl;

	//print values
	cout << "Frame " << f1->frame_num() << ": " << endl
		 << " Score 1: " << f1->score1() << endl
		 << " Score 2: " << f1->score2() << endl;

	cout << "Frame " << f2->frame_num() << ": " << endl
	     << " Score 1: " << f2->score1() << endl
		 << " Score 2: " << f2->score2() << endl;

	cout << "Frame " << f3->frame_num() << ": " << endl
	     << " Score 1: " << f3->score1() << endl
		 << " Score 2: " << f3->score2() << endl;

	
	// What's the point of everything before this?
	// That's not how the instructions want us to create and connect all the frames, 
	//  or how we're supposed to print the output, so
	//  why is this here by default?
	// Why only make 3 frames?
	// Are these supposed to be examples?
	// Why is the update_scores method always called twice consecutively?
	// 
	// This default code makes no sense.
	// 
	// I can only assume that all of these exist only for testing purposes.
	

	
	// 	I assume that this is test code and should be commented out in the final version,
	//	but the structure of this code should be present elsewhere in the final version.
	//iterate through linked list and print values
	Bowling_Frame * traverse = f1;
	
	while(traverse) 	// while the current frame is not null, print data from it and then move to the next frame
	{
		cout << "Frame " << traverse->frame_num() << ": " << endl
		 	 << " Score 1: " << traverse->score1() << endl
		 	 << " Score 2: " << traverse->score2() << endl;

		// if score 3 exists, print the value for score 3
		if (traverse->score3() != 0)
		{	
			cout << " Score 3: " << traverse->score3() << endl;
		}

		traverse = traverse->next_frame(); // move to the next frame, even if the next frame is null
	}

}
