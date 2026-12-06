#include "organizer.hpp"
#include "file_manager.hpp"

#include <iostream>

int main(int argc, char* argv[])
{
	//check if given input
	if(argc <= 1)
	{
		throw std::runtime_error("error: must pass directory to organize");
	}
	//read files from filesystem
	std::cout << "Reading files from filesystem...\n\n";
	std::vector files = list_files(argv[1]);	

	//run organizer on given files
	std::cout << "Running organizer on files...\n\n";
	Organizer organizer;
	OrganizationResult result = organizer.organize(files);
	
	//write organized directory into filesystem
	std::cout << "Writing organization into filesystem...\n\n";
	write_files(argv[1], result, false);

	std::cout << "Done!\n\n";
}
