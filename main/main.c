#include "Hardware.h"



int main(void)
{

	hardware_init();
	software_init();

  while(1)
  {
    analog_state_update();
  }
}



