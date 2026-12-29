using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using USILogicLayer.Protocol;
using Extensions.ByteArrayExtensions;
using DataAccessLayer;
using System.Threading;
using System.IO;
using Extensions.Loggers;
using USILogicLayer.Algorithms.Algorithm_Forms;
using System.Diagnostics;
using USILogicLayer.Algorithms;


namespace USILogicLayer.Algorithms
{
    public class ACM_J7_Diag : Algorithm
    {
        public ACM_J7_Diag(RayanDataModelDataSet.ECURow ECU, LogicManager logicManager)
                                                                            : base(ECU, logicManager)
        {
            Messages["ACM_J7_Diag_Canceled", Language.English] = "Operation canceled by user.";
            Messages["ACM_J7_Diag_Canceled", Language.Farsi] = "عملیات توسط کاربر لغو شد";

            Messages["ACM_J7_Diag_EnterDate", Language.English] = " EnterDate ";
            Messages["ACM_J7_Diag_EnterDate", Language.Farsi] = " تاریخ را وارد کنید ";

            Messages["ACM_J7_Diag_ECU_done", Language.English] = " Operation done ";
            Messages["ACM_J7_Diag_ECU_done", Language.Farsi] = " مقادیر وارد شده به درستی ثبت شد ";

            Messages["ACM_J7_Diag_OperationFailed", Language.English] = " Operation failed! ";
            Messages["ACM_J7_Diag_OperationFailed", Language.Farsi] = " عملیات با موفقیت انجام نشد! ";

            Messages["ACM_J7_Diag_tryagain", Language.English] = "Try again later";
            Messages["ACM_J7_Diag_tryagain", Language.Farsi] = "در فرصتی دیگر دوباره تلاش نمایید";

            Messages["ACM_J7_Diag_Precondition1", Language.English] = "The engine must be off and the ignition must be on. The vehicle must be on a flat surface and the gear lever must be in P or N position.";
            Messages["ACM_J7_Diag_Precondition1", Language.Farsi] = "موتور خاموش و سوییچ باز باشد. خودرو روی سطح صاف باشد و اهرم دنده روی حالت P یا N قرار داشته باشد.";

            Messages["ACM_J7_Diag_OperationStopped", Language.English] = "Operation stopped.";
            Messages["ACM_J7_Diag_OperationStopped", Language.Farsi] = "عملیات متوقف شد.";

            Messages["ACM_J7_Diag_OperationSucceeded", Language.English] = "Operation completed successfully.";
            Messages["ACM_J7_Diag_OperationSucceeded", Language.Farsi] = "عملیات با موفقیت انجام شد.";

            Messages["ACM_J7_Diag_OperationInProgress", Language.English] = "Operation is in progress.";
            Messages["ACM_J7_Diag_OperationInProgress", Language.Farsi] = "عملیات در حال انجام است.";

            Messages["ACM_J7_Diag_ResultCheckFailed", Language.English] = "Checking the result failed.";
            Messages["ACM_J7_Diag_ResultCheckFailed", Language.Farsi] = "بررسی نتیجه با شکست مواجه شد.";
        }
    }
}