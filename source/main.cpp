#include <fstream>
#include <iostream>

int main()
{
	std::ifstream uptime_file("/proc/uptime");

	if(!uptime_file.is_open())
	{
		std::cerr << "Error: Could not read /proc/uptime\n";
		return 1;
	}

	double uptime_seconds = 0.0;
    double idle_seconds = 0.0;


    uptime_file >> uptime_seconds >> idle_seconds;

    std::cout << "Embedded Device Monitoring Platform\n";
    std::cout << "System Uptime: " << uptime_seconds << " seconds\n";

    return 0;
}
