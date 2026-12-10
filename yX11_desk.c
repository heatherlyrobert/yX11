/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yX11.h"  
#include    "yX11_priv.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2009 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/



#define    MAX_DESK    10
typedef struct cDESK tDESK;
static struct cDESK {
   char          de_num;                    /* desktop sequence de_num            */
   char          de_curr;                   /* is this the current desktop?   */
   char          de_label     [LEN_LABEL];  /* english label for desktop      */
   short         de_wide;                   /* desktop height                 */
   short         de_tall;                   /* desktop height                 */
   char          de_nwin;                   /* count of windows on desktop    */
};
static tDESK S_desks [MAX_DESK];
char         S_ndesk      = 0;  /* total count                                */
char         S_cdesk      = 0;  /* current position                           */
char         S_udesk      = 0;  /* unit test position                         */



/*====================------------------------------------====================*/
/*===----                     program level                            ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
yx11_desk_purge         (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(initialize)---------------------*/
   for (i = 0; i < MAX_DESK; ++i) {
      S_desks [i].de_num       = -1;
      S_desks [i].de_curr      = '´';
      S_desks [i].de_label [0] = '\0';
      S_desks [i].de_wide      = -1;
      S_desks [i].de_tall      = -1;
      S_desks [i].de_nwin      =  0;
   }
   S_ndesk = 0;
   S_cdesk = 0;
   S_udesk = 0;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char yx11_desk_init       (void) { return yx11_desk_purge  (); }



/*====================------------------------------------====================*/
/*===----                    inventorying desk/win                     ----===*/
/*====================------------------------------------====================*/
static void      o___INVENTORY_______________o (void) {;}

char
yx11_desk__parse        (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   char       *p           = NULL;
   char       *q           = " ";
   char       *r           = NULL;
   char       *t           = NULL;
   double      x_val       =  0.0;
   char        n           =   -1;
   char        c           =    0;
   char        x_new       =  'y';
   char        x_num, x_curr;
   short       x_wide, x_tall;
   char        x_label     [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(prepare)------------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   DEBUG_DESK   yLOG_info    ("x_recd"    , x_recd);
   x_len = strlen (x_recd);
   DEBUG_DESK   yLOG_value   ("x_len"     , x_len);
   p = strtok_r (x_recd, q, &r);
   DEBUG_DESK   yLOG_point   ("p"         , p);
   /*---(walk fields)--------------------*/
   while (p != NULL) {
      /*---(prepare)---------------------*/
      DEBUG_DESK   yLOG_info    ("p"         , p);
      ++c;
      /*---(convert)---------------------*/
      --rce;  switch (c) {
      case 1  :  /*····················· desktop num */
         x_val = atoi (p);
         /*> n = yX11_win_verify (x_val);                                             <*/
         DEBUG_DESK   yLOG_value   ("verify"    , n);
         if (n < 0) {
            DEBUG_DESK   yLOG_note    ("new desktop");
            x_new = 'y';
            n = S_ndesk;
         } else {
            DEBUG_DESK   yLOG_note    ("existing desktop");
            x_new = '-';
         }
         DEBUG_DESK   yLOG_value   ("n"         , n);
         break;
      case 2  :  /*························· current */
         break;
      case 3  : case 4 : case 5 :
      case 6  : case 7 : case 8 : /*··········· skip */
         break;
      case 9  :  /*···························· size */
         break;
      case 10 :  /*··························· label */
         break;
      }
      /*---(save)------------------------*/
      switch (c) {
      case 1  :
         x_num  = x_val;   break;
      case 2  :
         if (p [0] == '*')  x_curr = '°';
         else               x_curr = '´';
         break;
      case 9  :
         t = strchr (p, 'x');
         DEBUG_DESK   yLOG_point   ("t"         , t);
         t [0] = '\0';
         ++t;
         DEBUG_DESK   yLOG_info    ("p"         , p);
         x_wide = atoi (p);
         DEBUG_DESK   yLOG_value   ("x_wide"    , x_wide);
         DEBUG_DESK   yLOG_info    ("t"         , t);
         x_tall = atoi (t);
         DEBUG_DESK   yLOG_value   ("x_tall"    , x_tall);
         break;
      case 10 :
         ystrlcpy (x_label, p, LEN_LABEL);
         break;
      }
      /*---(next)------------------------*/
      if (c >= 10)  break;
      p = strtok_r (NULL  , q, &r);
      DEBUG_DESK   yLOG_point   ("p"         , p);
      /*---(done)------------------------*/
   }
   /*---(check for trouble)--------------*/
   DEBUG_DESK   yLOG_value   ("c"         , c);
   --rce;  if (c < 10) {
      DEBUG_DESK   yLOG_note    ("not enough fields read");
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save data)----------------------*/
   S_desks [n].de_num   = x_num;
   S_desks [n].de_curr  = x_curr;
   S_desks [n].de_wide  = x_wide;
   S_desks [n].de_tall  = x_tall;
   ystrlcpy (S_desks [n].de_label, x_label, LEN_LABEL);
   /*---(update count)-------------------*/
   if (x_new == 'y')   ++S_ndesk;
   DEBUG_DESK   yLOG_value   ("s_ndesk"   , S_ndesk);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yx11_desk_inventory     (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   char        t           [LEN_LABEL] = "";
   int         i           =    0;
   int         x_len       =    0;
   char       *p           = NULL;
   char       *q           = " ";
   char       *r           = NULL;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   yx11_desk_purge ();
   /*---(generate data)------------------*/
   if (a_real == 'y') {
      system ("chmod 0666 /tmp/yX11_desktops.txt 2>&1  > /dev/null");
      rc = system ("wmctrl -d > /tmp/yX11_desktops.txt");
   }
   /*---(open)---------------------------*/
   f = fopen ("/tmp/yX11_desktops.txt", "rt");
   DEBUG_DESK   yLOG_point   ("fopen"     , f);
   --rce;  if (f == NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read and inventory)-------------*/
   i = 0;
   while (1) {
      fgets (x_recd, LEN_RECD, f);
      if (feof (f))     break;
      x_len = strlen (x_recd);
      if (x_len < 10)  continue;
      if (x_recd [x_len - 1] == '\n')   x_recd [--x_len] = '\0';
      DEBUG_DESK   yLOG_complex ("x_recd"    , "%d) %2d[%s]", S_ndesk, x_len, x_recd);
      if (x_len < 25)  continue;
      p = strtok_r (x_recd, q, &r);
      S_desks [S_ndesk].de_num   = atol (p);
      p = strtok_r (NULL  , q, &r);
      S_desks [S_ndesk].de_curr = p [0];
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , q, &r);
      p = strtok_r (NULL  , "x", &r);
      S_desks [S_ndesk].de_wide = atoi (p);
      p = strtok_r (NULL  , q, &r);
      S_desks [S_ndesk].de_tall = atoi (p);
      x_len = strlen (p);
      p += x_len + 1;
      ystrltrim (p, ySTR_BOTH, LEN_DESC);
      ystrlcpy (S_desks [S_ndesk].de_label, p, LEN_LABEL);
      DEBUG_DESK   yLOG_complex ("result"    , "%d %c %-10.10s %4d %4d", S_desks [S_ndesk].de_num, S_desks [S_ndesk].de_curr, S_desks [S_ndesk].de_label, S_desks [S_ndesk].de_wide, S_desks [S_ndesk].de_tall);
      ++S_ndesk;
   }
   /*---(close)--------------------------*/
   rc = fclose (f);
   DEBUG_DESK   yLOG_value   ("fclose"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    searching and finding                     ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

char   yX11_desk_count   (void)  { return S_ndesk; }


/*====================------------------------------------====================*/
/*===----                       handling desktops                      ----===*/
/*====================------------------------------------====================*/
static void      o___DESKTOPS________________o (void) {;}

char
yx11_full_refresh       (char a_real)
{
   yx11_desk_inventory  ('y');
   yx11_win_inventory   ('y');
   yx11_win_get_active  ('y');
   return 0;
}

char
yX11_desk_current       (char *r_name)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   char        n           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(prepare)------------------------*/
   if (r_name != NULL)  ystrlcpy (r_name, "", LEN_LABEL);
   yx11_full_refresh  ('y');
   DEBUG_DESK   yLOG_value   ("S_ndesk"   , S_ndesk);
   /*---(search)-------------------------*/
   for (i = 0; i < S_ndesk; ++i) {
      /*---(filter)----------------------*/
      DEBUG_DESK   yLOG_complex ("checking"  , "%d %c %-10.10s %4d %4d", S_desks [i].de_num, S_desks [i].de_curr, S_desks [i].de_label, S_desks [i].de_wide, S_desks [i].de_tall);
      if (S_desks [i].de_curr != '*')  continue;
      /*---(found)-----------------------*/
      DEBUG_DESK   yLOG_note    ("FOUND");
      if (r_name != NULL)  ystrlcpy (r_name, S_desks [i].de_label, LEN_LABEL);
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
      return i;
   }
   /*---(trouble)------------------------*/
   DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
   return rce;
}

char
yx11_desktop__cursor    (char a_action, char a_move, char *r_name)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        t           [LEN_HUND]  = "";
   char        x_orig      [LEN_LABEL] = "";
   char        o           =    0;
   static char n           =    0;
   char        m           =   -1;
   char        x_tries     =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_complex ("args"      , "%c, %d, %p", a_action, a_move, r_name);
   /*---(prepare)------------------------*/
   if (r_name != NULL)  ystrlcpy (r_name, "", LEN_LABEL);
   o  = yX11_desk_current (x_orig); /* never assume, update */
   if (a_action == 'y')  n = o;
   DEBUG_DESK   yLOG_value   ("current"   , n);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_value   ("S_ndesk"   , S_ndesk);
   --rce;  if (n < 0 || S_ndesk == 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(direct move)--------------------*/
   --rce;  if (a_move >= 0 && a_move <= 9) {
      DEBUG_DESK   yLOG_note    ("move by reference");
      n = a_move;
   }
   else if (a_move >= '0' && a_move <= '9') {
      DEBUG_DESK   yLOG_note    ("move by reference");
      n = a_move - '0';
   }
   /*---(cursoring)----------------------*/
   else {
      switch (a_move) {
      case YDLST_HEAD :
         DEBUG_DESK   yLOG_note    ("move to first");
         n = 0;
         break;
      case YDLST_NEXT :  case 'k' :
         DEBUG_DESK   yLOG_note    ("move to next");
         ++n;
         break;
      case YDLST_CURR :
         DEBUG_DESK   yLOG_note    ("move to current");
         break;
      case YDLST_PREV :  case 'b' :
         DEBUG_DESK   yLOG_note    ("move to previous");
         --n;
         break;
      case YDLST_TAIL :
         DEBUG_DESK   yLOG_note    ("move to last");
         n = S_ndesk - 1;
         break;
      default  :
         DEBUG_DESK   yLOG_note    ("move not understood");
         DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(range checking)-----------------*/
   DEBUG_DESK   yLOG_value   ("requested" , n);
   --rce;  if (n < 0) {
      DEBUG_DESK   yLOG_note    ("before start, updated to head");
      n = 0;
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (n >= S_ndesk) {
      DEBUG_DESK   yLOG_note    ("before after end, updated to tail");
      n = S_ndesk - 1;
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(change desktop)-----------------*/
   if (a_action == 'y') {
      /*---(shortcut for no move)--------*/
      if (n == o) {
         if (r_name != NULL)  ystrlcpy (r_name, x_orig, LEN_LABEL);
         DEBUG_DESK   yLOG_exit    (__FUNCTION__);
         return o;
      }
      /*---(handle changes)--------------*/
      sprintf (t, "wmctrl -i -s %d", n);
      DEBUG_DESK   yLOG_info    ("t"         , t);
      rc = system (t);
      DEBUG_DESK   yLOG_value   ("system"    , rc);
      while (m != n && x_tries < 10) {
         m  = yX11_desk_current (r_name);
         if (n == m)  break;
         usleep (100000);  /* appears to have a update/caching delay */
         ++x_tries;
      }
      /*---(update current)-----------------*/
      DEBUG_DESK   yLOG_value   ("current"   , n);
   } else {
      if (r_name != NULL)  ystrlcpy (r_name, S_desks [n].de_label, LEN_LABEL);
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return n;
}



/*====================------------------------------------====================*/
/*===----                     counting assistance                      ----===*/
/*====================------------------------------------====================*/
static void      o___COUNTERS________________o (void) {;}

char
yx11_desk_addwin        (char a_desk)
{
   if (a_desk < 0 || a_desk >= S_ndesk)  return 0;
   ++S_desks [a_desk].de_nwin;
   return 0;
}

char
yx11_desk_subwin        (char a_desk)
{
   if (a_desk < 0 || a_desk >= S_ndesk)  return 0;
   --S_desks [a_desk].de_nwin;
   return 0;
}

char
yX11_desk_cursor        (char a_move, char *r_name)
{
   return yx11_desktop__cursor ('-', a_move, r_name);
}

char
yX11_desk_goto          (char a_move)
{
   return yx11_desktop__cursor ('y', a_move, NULL);
}

char
yx11_desktop__regex     (char a_action, char *a_regex, char *a_name, int *a_count)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         i           =    0;
   char        x_orig      [LEN_LABEL] = "";
   char        o           =    0;
   char        n           =    0;
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_complex ("args"      , "%c, %p, %p, %p", a_action, a_regex, a_name, a_count);
   /*---(prepare)------------------------*/
   if (a_name  != NULL)  ystrlcpy (a_name, "", LEN_LABEL);
   if (a_count != NULL)  *a_count = 0;
   /*---(defense)------------------------*/
   --rce;  if (a_regex == NULL || strlen (a_regex) == 0) {
      DEBUG_RPTG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update)-------------------------*/
   n  = o  = yX11_desk_current (x_orig); /* never assume, update */
   DEBUG_DESK   yLOG_value   ("current"   , n);
   /*---(compile)------------------------*/
   rc = yREGEX_comp (a_regex);
   DEBUG_RPTG   yLOG_value   ("comp"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_RPTG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check all)----------------------*/
   --rce;  for (i = 0; i < S_ndesk; ++i) {
      /*---(filter)----------------------*/
      DEBUG_DESK   yLOG_complex ("checking"  , "%d %c %-10.10s %4d %4d", S_desks [i].de_num, S_desks [i].de_curr, S_desks [i].de_label, S_desks [i].de_wide, S_desks [i].de_tall);
      rc = yREGEX_filter (S_desks [i].de_label);
      DEBUG_INPT   yLOG_value   ("exec"      , rc);
      if (rc <= 0)    continue;
      /*---(found)-----------------------*/
      DEBUG_DESK   yLOG_note    ("FOUND");
      ++c;
      if (c == 1) {
         if (a_name != NULL)  ystrlcpy (a_name, S_desks [n].de_label, LEN_LABEL);
         if (a_action == 'y') n = yX11_desk_goto (i);
         else                 n = i;
      }
   }
   /*---(trouble)------------------------*/
   if (c <= 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (a_count != NULL)  *a_count = c;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return n;
}

char
yX11_desk_find          (char *a_regex, char *r_name, int *r_count)
{
   return yx11_desktop__regex ('-', a_regex, r_name, r_count);
}



/*====================------------------------------------====================*/
/*===----                    fluxbox actions                           ----===*/
/*====================------------------------------------====================*/
static void      o___FLUXBOX_________________o (void) {;}

char yX11_desktop_prev      (void)  { return system("fluxbox-remote \"PrevWorkspace\""); }
char yX11_desktop_next      (void)  { return system("fluxbox-remote \"NextWorkspace\""); }

char yX11_desktop_prev_with (void)  { return system("fluxbox-remote \"TakeToPrevWorkspace\""); }
char yX11_desktop_next_with (void)  { return system("fluxbox-remote \"TakeToNextWorkspace\""); }

char yX11_window_prev       (void)  { return system("fluxbox-remote \"PrevWindow\""); }
char yX11_window_next       (void)  { return system("fluxbox-remote \"NextWindow\""); }



/*====================------------------------------------====================*/
/*===----                    debugging output                          ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;}

char*
yx11_desk__entry        (char a_type, char n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_HALF]  = "";
   char        x_fil       =  '.';
   char        x_num       [LEN_SHORT] = "";
   char        x_label     [LEN_TITLE] = "";
   char        x_wide      [LEN_SHORT] = "";
   char        x_tall      [LEN_SHORT] = "";
   char        x_nwin      [LEN_SHORT] = "";
   /*---(defenses)-----------------------*/
   if (n <  -2)        return "(underflow)";
   if (n >= S_ndesk)   return "(n/a)";
   if (n >= MAX_DESK)  return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2) {
      if (a_type == '-')  ystrlcpy (G_print, "nu  label---------------  C  wide tall  nw  Ïæ", LEN_HUND);
      else                ystrlcpy (G_print, "nu § label--------------- § C § wide § tall § nw § æ", LEN_HUND);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
      return G_print;
   }
   if (n == -1) {
      if (a_type == '-')  ystrlcpy (G_print, "·-  ´···················  ´  ···- ···-  ·-  Ïæ", LEN_HUND);
      else                ystrlcpy (G_print, "·- § ´··················· § ´ § ···- §···- § ·- § æ", LEN_HUND);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
      return G_print;
   }
   /*---(filler)-------------------------*/
   if (a_type == '-')  x_fil = '.';
   else                x_fil = '?';
   /*---(create)-------------------------*/
   ystrlcpy (x_num  , yconv_padn_direct (S_desks [n].de_num    ,  2, '†', x_fil, '?'), LEN_SHORT);
   ystrlcpy (x_label, yconv_pad_direct  (S_desks [n].de_label  , 20, '‡', x_fil, '*'), LEN_TITLE);
   ystrlcpy (x_wide , yconv_4direct     (S_desks [n].de_wide   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_SHORT);
   ystrlcpy (x_tall , yconv_4direct     (S_desks [n].de_tall   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_SHORT);
   ystrlcpy (x_nwin , yconv_padn_direct (S_desks [n].de_nwin   ,  2, '†', x_fil, '?'), LEN_SHORT);
   if (a_type == '-')  sprintf (G_print, "%-2.2s  %-20.20s  %c  %-4.4s %-4.4s  %-2.2s  Ï",       x_num, x_label, S_desks [n].de_curr, x_wide, x_tall, x_nwin);
   else                sprintf (G_print, "%-2.2s § %-20.20s § %c § %-4.4s § %-4.4s § %-2.2s § ", x_num, x_label, S_desks [n].de_curr, x_wide, x_tall, x_nwin);
   /*---(check for real file)------------*/
   if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
   /*---(complete)-----------------------*/
   return G_print;
}

char*  yx11_desk_titles   (void)   { return yx11_desk__entry ('-', -2); }
char*  yx11_desk_empty    (void)   { return yx11_desk__entry ('-', -1); }
char*  yx11_desk_entry    (char n) { return yx11_desk__entry ('-',  n); }



/*====================------------------------------------====================*/
/*===----                    unit testing accessor                     ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;}

char*            /* [------] unit test accessor ------------------------------*/
yX11__unit_desk         (char *a_question, int a_num)
{
   /*---(locals)-----------+-----+-----+-*/
   char        s           [LEN_LABEL];
   char        t           [LEN_RECD ];
   int         i           =    0;
   /*---(initialize)---------------------*/
   ystrlcpy (unit_answer, "DESK unit        : unknown request", LEN_RECD);
   yx11_full_refresh ('y');
   /*---(string testing)-----------------*/
   if      (strncmp (a_question, "count"   , 20)  == 0) {
      ystrlcpy (t, "", LEN_RECD);
      for (i = 0; i < MAX_DESK; ++i) {
         if (i < S_ndesk)  sprintf (s, "%2d", S_desks [i].de_num);
         else              sprintf (s, " -");
         if (i > 0)  ystrlcat (t, " ", LEN_RECD);
         ystrlcat (t, s  , LEN_RECD);
      }
      snprintf (unit_answer, LEN_RECD, "DESK count       : %2d %s", S_ndesk, t);
   }
   else if (strncmp (a_question, "entry"   , 20)  == 0) {
      if (a_num >= 0 && a_num < S_ndesk)
         snprintf (unit_answer, LEN_RECD, "DESK entry   (%1d) : %2d  %c  %-10.10s  %4dw  %4dt  %4d", a_num, S_desks [a_num].de_num, S_desks [a_num].de_curr, S_desks [a_num].de_label, S_desks [a_num].de_wide, S_desks [a_num].de_tall, S_desks [a_num].de_nwin);
      else
         snprintf (unit_answer, LEN_RECD, "DESK entry   (-) :  -  -  -              -w     -t     -");
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}


