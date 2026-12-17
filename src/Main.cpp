#include<iostream>
#include<Game.h>


int main(int argc,char*argv[])// good practice to have this paramters in our 
{
	//TODO:divide the responsibilites

	Game game;

	game.Initialize();

	game.Run();

	game.Destroy();


	
	return 0;
}

