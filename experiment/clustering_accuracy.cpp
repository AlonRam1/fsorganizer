#include "evaluation.hpp"

#include <string>

int main(int argc, char* argv[])
{
	if (argc > 1)
		get_organizer_accuracy(true, argv[1]);
	else
		get_organizer_accuracy(true);

        	

    
	return 0;
}
