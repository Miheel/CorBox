#include "timer.hpp"

void cor::time::sleep_for(long long duration)
{
	MilliTimer timer;
	timer.start();
	while (timer.elapsedTime() < duration)
	{
		// busy wait
		timer.stop();
	}
}
