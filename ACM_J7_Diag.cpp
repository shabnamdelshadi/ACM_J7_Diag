#include "ACM_J7_Diag.h"//Delshadi
#include "MSG_ACM_J7_Diag.h"
#include "ArrayTools.h"
#include "OtherHeader\ACM_J7_Diag_OH.h"
#include "UsefulMethods.h"

ACM_J7_Diag::ACM_J7_Diag(void)
{
}
ACM_J7_Diag::~ACM_J7_Diag(void)
{
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ACM_J7_Diag::PGearLearning(CommandAdorner* Command)
{   byte response[255] = {};
	byte start [2]={0x10,0x03};
	if ((OBDii.Send_Receive(sizeof(start), start, response, sizeof(response)) == null) || (response[0] == 0x7F))
		return false;
	if (!OBDii.Security_Pass(Command, 1))
		{
		Manager.BreakFlag = true;
		Command->State.IsFaulty = true;
		return false;
		} 
    byte frame1 [4]={0x31,0x01 ,0xDC,0xC0};	
		if ((OBDii.Send_Receive(sizeof(frame1), frame1, response, sizeof(response)) == null) || (response[0] == 0x7F))
						return false;					
	byte frame2 [4]={0x31,0x03 ,0xDC,0xC0};	
		if ((OBDii.Send_Receive(sizeof(frame2), frame2, response, sizeof(response)) == null) || (response[0] == 0x7F))
						return false;			
		if (response [4]==0)
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_OperationStopped, Yes, true))
			return false;
		}	
		else if (response [4]==1)
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_OperationSucceeded, Yes, true))
			return false;
		}
		else if (response [4]==2)
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_OperationInProgress, Yes, true))
			return false;
		}	
		else if (response [4]==3)
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_ResultCheckFailed, Yes, true))
			return false;
		}			
		else if (response [4]==4)
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_OperationFailed, Yes, true))
			return false;
		}	
		else
		{
			if(!OnShowMessage_Messages(ACM_J7_Diag_tryagain, Yes, true))
			return false;
		}					
		byte frame3 [4]={0x31,0x02 ,0xDC,0xC0};	
		if ((OBDii.Send_Receive(sizeof(frame3), frame3, response, sizeof(response)) == null) || (response[0] == 0x7F))
						return false;		
		
 return true;
}
			
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ACM_J7_Diag::Keyboard_Actuator(CommandAdorner* Command)
{
	
	byte response[255] = {};
	char MSG[20] = "";	
	if ((Command->DB->FaultCodeLength) == 0)
		{
			sprintf(MSG, "3 - 45");
			int Output = (u8)GetDecimalDataDialog(MSG, 3, 45);
			Output = (int)((Output *10));		
			CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, 2);
			OBDii.Send_Receive(Command_SendingFrames(Command, 2)->Lengh, Command_SendingFrames(Command, 2)->ByteFrame, response, sizeof(response));
			byte send_buff[6] = { sendFrame->ByteFrame[0], sendFrame->ByteFrame[1], sendFrame->ByteFrame[2],  sendFrame->ByteFrame[3], sendFrame->ByteFrame[4], Output };
			if ((OBDii.Send_Receive(sizeof(send_buff), send_buff, response, sizeof(response)) == null) || (response[0] == 0x7F))
					return false;
			delay_exitsuported(5000, null, true);			
		}		
	  CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, 3);
		OBDii.Send_Receive(Command_SendingFrames(Command, 3)->Lengh, Command_SendingFrames(Command, 3)->ByteFrame, response, sizeof(response));	
			if ((OBDii.Send_Receive(sendFrame->Lengh, sendFrame->ByteFrame, response, sizeof(response)) == null) || (response[0] 			== 0x7F))
				return false;
			
	return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ACM_J7_Diag::delay_exitsuported(u32 delay, char* msg, bool show_timer)
{
	u16 cunt = 10;
	char msg_2[255] = "";
	MSG_Redraw redraw = MSG_Redraw_true;
	while (delay && !Manager.BreakFlag)
	{
		Sleep(100);
		if ((msg || show_timer) && cunt == 10)
		{
			if (msg) sprintf(msg_2, "%s\n%s: [%02d : %02d]", (msg == null ? "" : msg), "Remaining Time", (delay / 60000), (delay % 60000) / 1000);
			else sprintf(msg_2, "%s: [%02d : %02d]", "Remaining Time", (delay / 60000), (delay % 60000) / 1000);
			OnShowMessage(msg_2, NoneWithoutWait, false, redraw);
			cunt = 0;
		}
		redraw = MSG_Redraw_false;
		cunt++;
		delay -= 100;
	}
	if (Manager.BreakFlag)
	{
		Manager.BreakFlag = false;
		GetLastKey();
		return false;
	}
	Sleep(delay % 100);
	return true;
}



