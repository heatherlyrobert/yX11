/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yX11.h"  
#include    "yX11_priv.h"
/*········´ ´·····················´ ´·········································*/



char       /*----: set up program urgents/debugging --------------------------*/
yX11__unit_quiet   (void)
{
   yX11_reset ();
   return 0;
}

char       /*----: set up program urgents/debugging --------------------------*/
yX11__unit_loud    (void)
{
   yLOGS_begin ("yX11" , YLOG_SYS, YLOG_NOISE);
   yURG_by_name  ("kitchen"      , YURG_ON);
   yURG_by_name  ("desk"         , YURG_ON);
   yURG_by_name  ("ystr"         , YURG_ON);
   DEBUG_DESK    yLOG_info     ("yX11"    , yX11_version   ());
   yX11_reset ();
   return 0;
}

char       /*----: stop logging ----------------------------------------------*/
yX11__unit_end     (void)
{
   yLOGS_end     ();
   return 0;
}

