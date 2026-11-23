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


// (this function was not here by default)
// 	function that, given the first frame of a player's frame linked list,
//	iterates through the player's linked list and outputs the score values
// 
// code for this method almost entirely copied from starter code further down
void output_frame_scores(Bowling_Frame * first_frame) 
{
	Bowling_Frame * traverse = first_frame;
	
	while(traverse) 	// while the current frame is not null, print data from it and then move to the next frame
	{
		cout << "Frame " << traverse->frame_num() << ": " << endl
		 	 << " Score 1: " << traverse->score1() << endl
		 	 << " Score 2: " << traverse->score2() << endl;

		// if score 3 exists, print the value for score 3 (I added this part) roll_three_
		if (traverse->roll3() == true)
		{	
			cout << " Score 3: " << traverse->score3() << endl;
		}

		traverse = traverse->next_frame(); // move to the next frame, even if the next frame is null
	}
}

// main method
int main(int argc, char *argv[])
{

	/* ARGUMENT VERIFICATION */
	/* The code should recieve one command line argument
		(in addition to the argument that is './a.out'),
		Here, ensure that the correct type and number of 
		command line arguments are given.					*/

	// Check that the right number of arguments was given.
	if (argc != 2) 
	{
		cout << "Usage: ./a.out <num_players>" << endl;
		return 1;
	}

	// convert the command line argument to an int
	int num_players = *argv[1] - '0';

	// Check that the command line argument given is within the correct range
	if ((num_players < 0) || (num_players > 9))
	{
		cout << "Usage: ./a.out <num_players>" << endl
			 << "<num_players> must be an int between 0 and 9" << endl;
		return 1;
	}

	//TESTING
	//cout << num_players << endl;

	// Print the number of players in this game
	cout << "Player count is: " << num_players << endl;

	
	/* CREATE THE PLAYER ARRAY */
	/* create an array of frame objects, of length equal to the number of players
		(that is, the number given by the command line arguement);
		this array will serve as a container for the head nodes of each player's
		linked list of frames. 														*/

	// create an array of Bowling_Frame pointers of the appropriate length
	Bowling_Frame *player_frames[num_players];
	


	// presumably, that which was here by default, which is below,
	// is only test code.
	// I don't see any other scenario where the default code makes any sense.

	/*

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
	//		USE THIS CODE INSIDE OF A LOOP FURTHER DOWN.
	//iterate through linked list and print values
	Bowling_Frame * traverse = f1;
	
	while(traverse) 	// while the current frame is not null, print data from it and then move to the next frame
	{
		cout << "Frame " << traverse->frame_num() << ": " << endl
		 	 << " Score 1: " << traverse->score1() << endl
		 	 << " Score 2: " << traverse->score2() << endl;

		// if score 3 exists, print the value for score 3 (I added this part)
		if (traverse->roll3() == true)
		{	
			cout << " Score 3: " << traverse->score3() << endl;
		}

		traverse = traverse->next_frame(); // move to the next frame, even if the next frame is null
	}

	*/
	
	
	
	/* Loop through the array,
		do the following for each positon (each player)*/

	/* For each position in the array of players,
		create a new Bowling_Frame object			*/
	for (int i = 0; i < num_players; i++)
	{
		player_frames[i] = new Bowling_Frame(1);
	}
	
	
	/* For each Bowling_Frame object in the array of players,
		repeatedly update the score and create the next frame until
		there are 10 total fully updated frames in that linked list.	*/
	
		/*
		To update each frame except the last, call update_scores() 
		on the root node twice.
		For the last frame, call update_scores() on the root node three times.
		*/
	for (int i = 0; i < num_players; i++)
	{

		// create a temporary pointer that points to the last
		//	frame in the linked list.
		//		Initially points to the first frame
		Bowling_Frame * last_frame = player_frames[i];

		// using a for loop that iterates 9 times,
		//	repeatedly call update_scores() on the first frame twice,
		// 	then add a new frame to the end of the linked list
		// 	and move the last_frame pointer forward to that new frame.
		for (int j = 1; j < 10; j++)
		{
			// call update_scores() twice for the current frame
			player_frames[i]->update_scores();
			player_frames[i]->update_scores();

			// create a new object to represent the next frame, held in a
			// temporary pointer
			Bowling_Frame * temp_frame = new Bowling_Frame(j + 1);

			// add the next frame to the end of the list,
			// properly linked to the rest of the list
			last_frame->next_frame(temp_frame);
			temp_frame->prev_frame(last_frame);

			// move the last_frame pointer forward
			last_frame = temp_frame;
		}

		// the for loop above should end with the 10th frame object
		// already created in the linked list, but not yet updated.

		// call update_score three times to update the score for the final frame
		player_frames[i]->update_scores();
		player_frames[i]->update_scores();
		player_frames[i]->update_scores();
	}
	
	/* For each Bowling_Frame object in the array of players,
		traverse through the linked list that starts at a given position
		in the array and print the score values from each frame.		*/
	for (int i = 0; i < num_players; i++)
	{
		// run the traverse method for each player's linked list of scores
		output_frame_scores(player_frames[i]);

		// After the "traverse" code block for each player, use the
		// current_game_total method.
		cout << endl << "Total Game Score for player " << (i + 1)
			<< ": " << current_game_total(player_frames[i]) << endl << endl;

	}

	/* Go back through all of the linked lists and deallocate all of the pointers
		so the code doesn't end up with memory leaks. */
	for (int i = 0; i < num_players; i++)
	{
		// create a temporary pointer to contain the element in the linked
		// list currently being manipulated;
		// initially points to the first value in the list
		Bowling_Frame * temp = player_frames[i];

		// while loop forward through the linked list
		//	Loop continues while the next frame after the temp pointer object is not null
		while(temp->next_frame())
		{
			temp = temp->next_frame(); // move the temp pointer forward in the list
			delete temp->prev_frame(); // free the heap memory from the previous frame
		}

		// free the heap memory from the last frame
		delete temp;

		// TESTING
		//cout << "Deleted the last frame for player " << (i + 1) << endl;
	}

	// deallocate heap memory associated with the array itself
	//	Not sure if this is necessary, but even if it isn't, doing this anyway
	//	shouldn't make things worse.
	//delete[] player_frames;
	//		Okay, nevermind, adding this did make things worse.
	//		Got an error that I think says I can't delete a pointer to an unallocated object,
	//		Which I think means that everything else was deallocated as it should have been?
	
	/*
	// TESTING - make sure that all of the objects in the list are null
	for (int i = 0; i < num_players; i++) 
	{
		
		if (player_frames[i] == nullptr) 
		{
			cout << "Position " << (i + 1) << " in the player array is empty" << endl;
		}
		
		//cout << "Position " << (i + 1) << " in the player array is " << player_frames[i] << endl;
	}
	*/
	
	/* If the code reaches this point, presumably the program executed successfully.
		Return a 1.																	*/
	return 0;

}
