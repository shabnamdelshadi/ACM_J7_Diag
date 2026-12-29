#ifndef __ACM_J7_DIAG_H
#define __ACM_J7_DIAG_H

#include "rayanmessage.h"
#include "Algorithm.h"

class ACM_J7_Diag : public BaseAlgorithm
{
public:
	virtual bool InternalSwitchCase(CommandAdorner* Command);
	const static u16 Class_ID;
	ACM_J7_Diag(void);
	~ACM_J7_Diag(void);
  
  bool PGearLearning(CommandAdorner* Command);
  bool Keyboard_Actuator(CommandAdorner* Command);

private:
bool delay_exitsuported(u32 delay, char* msg, bool show_timer);	
};
#endif //__ACM_J7_Diag_H
