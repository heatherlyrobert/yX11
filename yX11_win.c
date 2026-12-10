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


/*
 *   XGetInputFocus (YX_DISP, &x_win, &x_int);
 *
 *   XSetInputFocus (YX_DISP,  x_win, RevertToParent, timestamp);
 *
 *
 *
 *
 *
 */


#define    MAX_WINS   100
typedef struct cWINS tWINS;
static struct cWINS {
   /*---(reference)---------*/
   long        wi_winid;                    /* system's window id             */
   char        wi_hex         [LEN_TERSE];  /* window's id in hex             */
   /*---(key data)----------*/
   char        wi_title       [LEN_HUND];   /* window's current title         */
   char        wi_focus;                    /* is window the current focus    */
   char        wi_type;                     /* window use based on title      */
   /*---(position)----------*/
   char        wi_desk;                     /* window's current desktop       */
   short       wi_left;                     /* leftmost corner position       */
   short       wi_topp;                     /* topmost corner position        */
   char        wi_scrn;                     /* top or bottom screen           */
   char        wi_locn;                     /* standard screen positions      */
   short       wi_wide;                     /* window's width                 */
   short       wi_tall;                     /* window's height                */
   char        wi_size;                     /* standard screen sizes          */
   /*---(internal)----------*/
   char        wi_mark;                     /* used when iterating            */
   char        wi_update;                   /* to find closed/old windows     */
   /*---(done)--------------*/
};
static tWINS S_wins  [MAX_WINS];
static int   S_nwin       = 0;  /* total count                                */
static int   S_cwin       = 0;  /* current position                           */
static int   S_uwin       = 0;  /* unit current position                      */






/*====================------------------------------------====================*/
/*===----                       program level                          ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
yx11_win__wipe          (int n)
{
   char        rce         =  -10;
   --rce;  if (n < 0)           return rce;
   --rce;  if (n >= MAX_WINS)  return rce;
   /*---(reference)------*/
   S_wins [n].wi_winid     =  0;
   S_wins [n].wi_hex   [0] = '\0';
   S_wins [n].wi_title [0] = '\0';
   S_wins [n].wi_focus     = '´';
   S_wins [n].wi_type      = '´';
   /*---(position)-------*/
   S_wins [n].wi_desk      =  0;
   S_wins [n].wi_left      =  0;
   S_wins [n].wi_topp      =  0;
   S_wins [n].wi_scrn      = '´';
   S_wins [n].wi_locn      = '´';
   S_wins [n].wi_wide      =  0;
   S_wins [n].wi_tall      =  0;
   S_wins [n].wi_size      = '´';
   /*---(internal)-------*/
   S_wins [n].wi_mark      = '´';
   S_wins [n].wi_update    = '´';
   /*---(done)-----------*/
   return 0;
}

char
yx11_win_purge          (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(initialize)---------------------*/
   for (i = 0; i < MAX_WINS; ++i)   yx11_win__wipe (i);
   S_nwin = 0;
   S_cwin = 0;
   S_uwin = 0;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yx11_win_init           (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(initialize)---------------------*/
   yx11_win_purge ();
   yx11_yvikeys_purge ();
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    window inventory                          ----===*/
/*====================------------------------------------====================*/
static void      o___INVENTORY_______________o (void) {;}

char
yx11_win__type          (char a_title [LEN_HUND])
{
   if (a_title == NULL)  return '´';
   if (strstr (a_title, "VIM") != NULL)  return 'v';
   return '´';
}

char
yx11_win__parse         (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   char       *p           = NULL;
   char       *q           = " ";
   char       *r           = NULL;
   double      x_val       =  0.0;
   int         l           =    0;
   char        c           =    0;
   int         n           =    0;
   char        x_new       =  '-';
   int         x_winid     =    0;
   char        x_hex       [LEN_TERSE] = "";
   short       x_desk, x_left, x_topp, x_wide, x_tall;
   char        x_title     [LEN_HUND]  = "";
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
      case 1 :  /*·················· window id */
         DEBUG_DESK   yLOG_note    ("hexidecimal input");
         rc = yconv_2hex (p, NULL, &x_val);
         DEBUG_DESK   yLOG_value   ("2hex"      , rc);
         if (rc < 0) {
            DEBUG_DESK   yLOG_note    ("string was proper hexidecimal");
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         DEBUG_DESK   yLOG_value   ("x_val"     , x_val);
         break;
      case 2 : case 3 : case 4 :
      case 5 : case 6 :  /*········ desk, left, topp, wide, tall */
         DEBUG_DESK   yLOG_note    ("number as string");
         x_val = atoi (p);
         DEBUG_DESK   yLOG_value   ("x_val"     , x_val);
         if (x_val == 0.0 && strcmp (p, "0") != 0) {
            DEBUG_DESK   yLOG_note    ("string was not numeric");
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         DEBUG_DESK   yLOG_value   ("x_val"     , x_val);
         break;
      case 7 :  /*················· machine, title */
         DEBUG_DESK   yLOG_note    ("string");
         x_val = 0;
         break;
      }
      /*---(save)------------------------*/
      switch (c) {
      case 1 :
         n = yX11_win_verify (x_val);
         DEBUG_DESK   yLOG_value   ("verify"    , n);
         if (n < 0) {
            DEBUG_DESK   yLOG_note    ("new window");
            x_new = 'y';
            n = S_nwin;
         } else {
            DEBUG_DESK   yLOG_note    ("existing window");
            x_new = '-';
         }
         DEBUG_DESK   yLOG_value   ("n"         , n);
         x_winid = x_val;
         rc = yconv_4hex (0, x_val, LEN_TERSE, 'f', '0', x_hex);
         ystrldchg (x_hex, '0', '·', LEN_LABEL);
         DEBUG_DESK   yLOG_value   ("4hex"      , rc);
         DEBUG_DESK   yLOG_info    ("wi_hex"    , x_hex);
      case 2 :
         if (x_val < 0 || x_val > 7) {
            DEBUG_DESK   yLOG_note    ("had to fix desktop number");
            x_val = 0;
         }
         x_desk = x_val;
         break;
      case 3 :
         x_left = x_val;   break;
      case 4 :
         x_topp = x_val;   break;
      case 5 :
         x_wide = x_val;   break;
      case 6 :
         x_tall = x_val;   break;
      case 7 :
         l = strlen (p);
         DEBUG_DESK   yLOG_value   ("l"         , l);
         p += l + 1;
         if (p > x_recd + x_len) {
            DEBUG_DESK   yLOG_note    ("no room for window title");
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         DEBUG_DESK   yLOG_value   ("l"         , l);
         ystrltrim (p, ySTR_BOTH, LEN_RECD);
         l = strlen (p);
         DEBUG_DESK   yLOG_value   ("l"         , l);
         if (l <= 0) {
            DEBUG_DESK   yLOG_note    ("only spaces where title should be");
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         ystrlcpy (x_title, p, LEN_HUND);
         break;
      }
      /*---(next)------------------------*/
      if (c >= 7)  break;
      p = strtok_r (NULL  , q, &r);
      DEBUG_DESK   yLOG_point   ("p"         , p);
      /*---(done)------------------------*/
   }
   /*---(check for trouble)--------------*/
   DEBUG_DESK   yLOG_value   ("c"         , c);
   --rce;  if (c < 7) {
      DEBUG_DESK   yLOG_note    ("string was not numeric");
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save data)----------------------*/
   S_wins [n].wi_winid = x_winid;
   ystrlcpy (S_wins [n].wi_hex, x_hex, LEN_TERSE);
   S_wins [n].wi_desk  = x_desk;
   S_wins [n].wi_left  = x_left;
   S_wins [n].wi_topp  = x_topp;
   S_wins [n].wi_wide  = x_wide;
   S_wins [n].wi_tall  = x_tall;
   ystrlcpy (S_wins [n].wi_title, x_title, LEN_HUND);
   /*---(calculated items)---------------*/
   S_wins [n].wi_type =  yx11_win__type (p);
   S_wins [n].wi_size =  yx11_loc_by_size (S_wins [n].wi_wide, S_wins [n].wi_tall, NULL);
   S_wins [n].wi_locn =  yx11_loc_by_locn (S_wins [n].wi_size, S_wins [n].wi_left, S_wins [n].wi_topp, NULL, &(S_wins [n].wi_scrn));
   /*---(add to desktop)-----------------*/
   yx11_desk_addwin (S_wins [n].wi_desk);
   DEBUG_DESK   yLOG_char    ("x_new"     , x_new);
   if (x_new == 'y')   ++S_nwin;
   DEBUG_DESK   yLOG_value   ("s_nwin"    , S_nwin);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yx11_win_inventory      (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   char        x_cmd       [LEN_HUND]  = "";
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   int         x_read      =    0;
   int         x_accept    =    0;
   int         x_failed    =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   yx11_win_purge  ();
   /*---(generate data)------------------*/
   if (a_real == 'y') {
      ystrlcpy (x_file, YX_WINDOWS, LEN_HUND);
      snprintf (x_cmd , LEN_HUND, "chmod 0666 %s  > /dev/null  2>&1", x_file);
      system   (x_cmd);
      snprintf (x_cmd , LEN_HUND, "wmctrl -G -l > %s  2> /dev/null" , x_file);
      system   (x_cmd);
   } else {
      ystrlcpy (x_file, YX_UWINDOWS, LEN_HUND);
   }
   /*---(open)---------------------------*/
   rc = yENV_open (x_file, "", 'r', &f);
   DEBUG_DESK   yLOG_value   ("open"      , rc);
   DEBUG_DESK   yLOG_point   ("f"         , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read and inventory)-------------*/
   while (1) {
      /*---(read and filter)-------------*/
      rc = yENV_read (f, '-', '-', '-', '-', &x_read, &x_accept, x_recd, NULL, &x_len);
      DEBUG_DESK   yLOG_value   ("read"      , rc);
      if (rc <  0) {
         DEBUG_DESK   yLOG_note    ("trouble reading");
         break;
      }
      if (rc == RC_DONE) {
         DEBUG_DESK   yLOG_note    ("end-of-file");
         break;
      }
      DEBUG_DESK   yLOG_complex ("x_recd"    , "%d) %2d[%s]", S_nwin, x_len, x_recd);
      /*---(parse)-----------------------*/
      rc = yx11_win__parse (x_recd);
      DEBUG_DESK   yLOG_value   ("parse"     , rc);
      if (rc <  0) {
         DEBUG_DESK   yLOG_note    ("record failed");
         ++x_failed;
      }
      /*---(done)------------------------*/
   }
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_DESK   yLOG_value   ("fclose"    , rc);
   DEBUG_DESK   yLOG_point   ("f"         , f);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(report-out)---------------------*/
   DEBUG_DESK   yLOG_value   ("x_read"    , x_read);
   DEBUG_DESK   yLOG_value   ("x_accept"  , x_accept);
   DEBUG_DESK   yLOG_value   ("x_failed"  , x_failed);
   if (x_failed > 0) {
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yx11_win__parse_active  (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   char       *p           = NULL;
   char       *q           = " \t";
   char       *r           = NULL;
   ullong      x_winid     =    0;
   int         i           =    0;
   char        x_done      =  '-';
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(clear active markers)-----------*/
   for (i = 0; i < S_nwin; ++i)  S_wins [i].wi_focus = '´';
   /*---(prepare)------------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   DEBUG_DESK   yLOG_info    ("x_recd"    , x_recd);
   x_len = strlen (x_recd);
   DEBUG_DESK   yLOG_value   ("x_len"     , x_len);
   /*---(skip label)---------------------*/
   p = strtok_r (x_recd, q, &r);
   DEBUG_DESK   yLOG_point   ("p"         , p);
   /*---(get window id)------------------*/
   p = strtok_r (NULL  , q, &r);
   DEBUG_DESK   yLOG_point   ("p"         , p);
   DEBUG_DESK   yLOG_info    ("p"         , p);
   yconv_2hex (p, &x_winid, NULL);
   DEBUG_DESK   yLOG_ullong  ("x_winid"   , x_winid);
   /*---(mark window)--------------------*/
   for (i = 0; i < S_nwin; ++i) {
      DEBUG_DESK   yLOG_complex ("checking"  , "%d %10d %2d %s", i, S_wins [i].wi_winid, S_wins [i].wi_desk, S_wins  [i].wi_title);
      if (S_wins [i].wi_winid != x_winid)    continue;
      S_wins [i].wi_focus = '°';
      x_done = 'y';
      break;
   }
   DEBUG_DESK   yLOG_char    ("x_done"    , x_done);
   --rce;  if (x_done != 'y') {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yx11_win_active         (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   char        x_cmd       [LEN_HUND]  = "";
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(generate data)------------------*/
   if (a_real == 'y') {
      ystrlcpy (x_file, YX_ACTIVE, LEN_HUND);
      snprintf (x_cmd , LEN_HUND, "chmod 0666 %s  > /dev/null  2>&1", x_file);
      system   (x_cmd);
      snprintf (x_cmd , LEN_HUND, "xprop -root 32x '\t$0' _NET_ACTIVE_WINDOW > %s  2> /dev/null" , x_file);
      system   (x_cmd);
      snprintf (x_cmd , LEN_HUND, "echo \"\n\" >> %s" , x_file);  /* add trailing newline for parsing */
      system   (x_cmd);
   } else {
      ystrlcpy (x_file, YX_UACTIVE, LEN_HUND);
   }
   /*---(open)---------------------------*/
   rc = yENV_open (x_file, "", 'r', &f);
   DEBUG_DESK   yLOG_value   ("open"      , rc);
   DEBUG_DESK   yLOG_point   ("f"         , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read and filter)-------------*/
   rc = yENV_read (f, '-', '-', '-', '-', NULL, NULL, x_recd, NULL, &x_len);
   DEBUG_DESK   yLOG_value   ("read"      , rc);
   --rce;  if (rc <  0) {
      DEBUG_DESK   yLOG_note    ("trouble reading");
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (rc == RC_DONE) {
      DEBUG_DESK   yLOG_note    ("end-of-file");
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_complex ("x_recd"    , "%d) %2d[%s]", S_nwin, x_len, x_recd);
   /*---(parse and add)------------------*/
   rc = yx11_win__parse_active (x_recd);
   DEBUG_DESK   yLOG_value   ("parse"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_DESK   yLOG_value   ("fclose"    , rc);
   DEBUG_DESK   yLOG_point   ("f"         , f);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                   searching and finding                      ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

short  yX11_win_count   (void)  { return S_nwin; }

short
yx11_win__search        (char a_type, char a_dir, long a_winid, char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, short *r_count, char d_entry [LEN_HALF])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       n           =   -1;
   int         i           =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_winid != NULL)  *r_winid = -1;
   if (r_hex   != NULL)  strcpy (r_hex  , "");
   if (r_title != NULL)  strcpy (r_title, "");
   if (r_focus != NULL)  *r_focus = '·';
   if (r_type  != NULL)  *r_type  = '·';
   if (r_desk  != NULL)  *r_desk  =  -1;
   if (r_left  != NULL)  *r_left  =  -1;
   if (r_topp  != NULL)  *r_topp  =  -1;
   if (r_scrn  != NULL)  *r_scrn  = '·';
   if (r_locn  != NULL)  *r_locn  = '·';
   if (r_wide  != NULL)  *r_wide  =  -1;
   if (r_tall  != NULL)  *r_tall  =  -1;
   if (r_size  != NULL)  *r_size  = '·';
   if (r_count != NULL)  *r_count =   0;
   if (d_entry != NULL)  strcpy (d_entry, "");
   /*---(quick-out)----------------------*/
   DEBUG_DESK   yLOG_value   ("S_nwin"    , S_nwin);
   --rce;  if (S_nwin == 0) {
      if (d_entry != NULL) strcpy (d_entry, "(empty)");
      DEBUG_DESK    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_char    ("a_type"    , a_type);
   /*---(cursoring)----------------------*/
   --rce;  if (a_type == '>') {
      DEBUG_DESK   yLOG_char    ("a_dir"     , a_dir);
      n = S_cwin;
      DEBUG_CONF    yLOG_value   ("n"         , n);
      switch (a_dir) {
      case YDLST_HEAD  : case YDLST_DHEAD : case YDLST_MHEAD :
         DEBUG_CONF    yLOG_note    ("go to head");
         n = 0;            break;
      case YDLST_PREV  : case YDLST_DPREV : case YDLST_MPREV :
         DEBUG_CONF    yLOG_note    ("go to prev");
         --n;              break;
      case YDLST_CURR  : case YDLST_DCURR :
         DEBUG_CONF    yLOG_note    ("stay at current");
         break;
      case YDLST_NEXT  : case YDLST_DNEXT : case YDLST_MNEXT :
         DEBUG_CONF    yLOG_note    ("go to next");
         ++n;              break;
      case YDLST_TAIL  : case YDLST_DTAIL : case YDLST_MTAIL :
         DEBUG_CONF    yLOG_note    ("go to tail");
         n = S_nwin - 1;   break;
      default  :
         DEBUG_DESK   yLOG_note    ("move not understood");
         DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_CONF    yLOG_value   ("n"         , n);
      /*---(handle filtered)-------------*/
      switch (a_dir) {
      case YDLST_MHEAD :
         DEBUG_CONF    yLOG_note    ("go to first filtered");
         for (; n < S_nwin; ++n)  { if (S_wins [n].wi_mark == '°')  break; }
         break;
      case YDLST_MPREV :
         DEBUG_CONF    yLOG_note    ("go to prev filtered");
         for (; n >= 0; --n)      { if (S_wins [n].wi_mark == '°')  break; } 
         break;
      case YDLST_MNEXT :
         DEBUG_CONF    yLOG_note    ("go to next filtered");
         for (; n < S_nwin; ++n)  { if (S_wins [n].wi_mark == '°')  break; }
         break;
      case YDLST_MTAIL :
         DEBUG_CONF    yLOG_note    ("go to last filtered");
         for (; n >= 0; --n)      { if (S_wins [n].wi_mark == '°')  break; }
         break;
      }
      DEBUG_CONF    yLOG_value   ("n"         , n);
      /*---(check limits)----------------*/
      if (n < 0) {
         DEBUG_CONF    yLOG_note    ("attempted to go before head");
         if (d_entry != NULL) strcpy (d_entry, "(underrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (n >= MAX_WINS) {
         DEBUG_CONF    yLOG_note    ("attempted to go after max");
         if (d_entry != NULL) strcpy (d_entry, "(overrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (n >= S_nwin) {
         DEBUG_CONF    yLOG_note    ("attempted to go after tail");
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(by window id)-------------------*/
   else if (a_type != 0 && strchr ("wR°", a_type) != NULL) {
      DEBUG_CONF   yLOG_value   ("a_winid"   , a_winid);
      /*---(compile)------------------------*/
      if (a_type == 'R') {
         /*---(clear active markers)-----------*/
         for (i = 0; i < S_nwin; ++i)  S_wins [i].wi_mark  = '´';
         /*---(compile regex)------------------*/
         DEBUG_RPTG   yLOG_info    ("a_regex"   , a_regex);
         rc = yREGEX_comp (a_regex);
         DEBUG_RPTG   yLOG_value   ("comp"      , rc);
         if (rc < 0) {
            DEBUG_RPTG   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         /*---(done)---------------------------*/
      }
      n = -1;
      for (i = 0; i < S_nwin; ++i) {
         /*---(filter)-------------------*/
         if (a_type == 'w' && S_wins [i].wi_winid != a_winid)  continue;
         if (a_type == '°' && S_wins [i].wi_focus != '°')      continue;
         /*---(regex)--------------------*/
         if (a_type == 'R') {
            rc = yREGEX_filter (S_wins [i].wi_title);
            DEBUG_RPTG   yLOG_value   ("regex"     , rc);
            if (rc != 1)  continue;
            S_wins [i].wi_mark  = '°';
         }
         /*---(found)--------------------*/
         ++c;
         if (n < 0)  n  = i;
         if (a_type == 'R')   continue;
         break;
         /*---(done)---------------------*/
      }
      /*---(identify trouble)------------*/
      DEBUG_CONF    yLOG_value   ("n"         , n);
      DEBUG_CONF    yLOG_value   ("c"         , c);
      --rce;  if (n < 0) {
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(trouble)------------------------*/
   else {
      DEBUG_CONF    yLOG_note    ("no viable search type provided");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save position)------------------*/
   S_cwin  = n;
   /*---(save-back)----------------------*/
   if (r_winid != NULL)  *r_winid = S_wins [n].wi_winid;
   if (r_hex   != NULL)  ystrlcpy (r_hex  , S_wins [n].wi_hex  , LEN_TERSE);
   if (r_title != NULL)  ystrlcpy (r_title, S_wins [n].wi_title, LEN_HUND);
   if (r_focus != NULL)  *r_focus = S_wins [n].wi_focus;
   if (r_type  != NULL)  *r_type  = S_wins [n].wi_type;
   if (r_desk  != NULL)  *r_desk  = S_wins [n].wi_desk;
   if (r_left  != NULL)  *r_left  = S_wins [n].wi_left;
   if (r_topp  != NULL)  *r_topp  = S_wins [n].wi_topp;
   if (r_scrn  != NULL)  *r_scrn  = S_wins [n].wi_scrn;
   if (r_locn  != NULL)  *r_locn  = S_wins [n].wi_locn;
   if (r_wide  != NULL)  *r_wide  = S_wins [n].wi_wide;
   if (r_tall  != NULL)  *r_tall  = S_wins [n].wi_tall;
   if (r_size  != NULL)  *r_size  = S_wins [n].wi_size;
   if (r_count != NULL)  *r_count = c;
   if (d_entry != NULL)  ystrlcpy (d_entry, yx11_win_entry (n) , LEN_HALF);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return n;
}

short
yX11_win_by_cursor      (char a_dir, long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF])
{
   return yx11_win__search ('>', a_dir, -1, NULL, r_winid, r_hex, r_title, r_focus, r_type, r_desk, r_left, r_topp, r_scrn, r_locn, r_wide, r_tall, r_size, NULL, d_entry);
}

short
yX11_win_by_winid       (long a_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF])
{
   return yx11_win__search ('w', -1, a_winid, NULL, NULL, r_hex, r_title, r_focus, r_type, r_desk, r_left, r_topp, r_scrn, r_locn, r_wide, r_tall, r_size, NULL, d_entry);
}

short
yX11_win_verify         (long a_winid)
{
   return yx11_win__search ('w', -1, a_winid, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
}

short
yX11_win_focused        (long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF])
{
   return yx11_win__search ('°', -1, -1, NULL, r_winid, r_hex, r_title, r_focus, r_type, r_desk, r_left, r_topp, r_scrn, r_locn, r_wide, r_tall, r_size, NULL, d_entry);
}

long
yX11_win_now            (void)
{
   short       rc          =    0;
   long        x_winid     =    0;
   rc = yx11_win__search ('°', -1, -1, NULL, &x_winid, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   if (rc < 0)  return rc;
   return x_winid;
}

short
yX11_win_where          (long a_winid, char *r_desk, int *r_left, int *r_topp, int *r_wide, int *r_tall)
{
   return yx11_win__search ('w', -1, a_winid, NULL, NULL, NULL, NULL, NULL, NULL, r_desk, r_left, r_topp, NULL, NULL, r_wide, r_tall, NULL, NULL, NULL);
}

short
yX11_win_by_regex       (char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF])
{
   short       rc          =    0;
   short       c           =    0;
   rc = yx11_win__search ('R', -1, -1, a_regex, r_winid, r_hex, r_title, r_focus, r_type, r_desk, r_left, r_topp, r_scrn, r_locn, r_wide, r_tall, r_size, &c, d_entry);
   if (rc < 0)  return rc;
   return c;
}

/*> long                                                                                                                                  <* 
 *> yX11_win_current        (char r_title [LEN_HUND], char *r_desk)                                                                       <* 
 *> {                                                                                                                                     <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                           <* 
 *>    char        rce         =  -10;                                                                                                    <* 
 *>    int         i           =    0;                                                                                                    <* 
 *>    char        n           =    0;                                                                                                    <* 
 *>    /+---(header)-------------------------+/                                                                                           <* 
 *>    DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                                                                          <* 
 *>    /+---(prepare)------------------------+/                                                                                           <* 
 *>    if (r_title != NULL)  strcpy (r_title, "");                                                                                        <* 
 *>    if (r_desk != NULL)  *r_desk = -1;                                                                                                 <* 
 *>    yx11_full_refresh  ('y');                                                                                                          <* 
 *>    DEBUG_DESK   yLOG_value   ("S_nwin"    , S_nwin);                                                                                  <* 
 *>    /+---(search)-------------------------+/                                                                                           <* 
 *>    for (i = 0; i < S_nwin; ++i) {                                                                                                     <* 
 *>       /+---(filter)----------------------+/                                                                                           <* 
 *>       DEBUG_DESK   yLOG_complex ("checking"  , "%d %10d %2d %s", i, S_wins [i].wi_winid, S_wins [i].wi_desk, S_wins  [i].wi_title);   <* 
 *>       if (S_wins [i].wi_focus != '*')  continue;                                                                                       <* 
 *>       /+---(found)-----------------------+/                                                                                           <* 
 *>       DEBUG_DESK   yLOG_note    ("FOUND");                                                                                            <* 
 *>       if (r_title != NULL)  ystrlcpy (r_title, S_wins [i].wi_title, LEN_HUND);                                                        <* 
 *>       if (r_desk != NULL)  *r_desk = S_wins [i].wi_desk;                                                                              <* 
 *>       DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                                                       <* 
 *>       return S_wins [i].wi_winid;                                                                                                     <* 
 *>    }                                                                                                                                  <* 
 *>    /+---(trouble)------------------------+/                                                                                           <* 
 *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                                                     <* 
 *>    return rce;                                                                                                                        <* 
 *> }                                                                                                                                     <*/



/*====================------------------------------------====================*/
/*===----                    debugging output                          ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;}

char*
yx11_win__entry         (char a_type, int n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_HALF]  = "";
   char        x_fil       =  '.';
   char        x_num       [LEN_SHORT] = "";
   char        x_winid     [LEN_LABEL] = "";
   char        x_hex       [LEN_TERSE] = "";
   char        x_title     [LEN_HUND]  = "";
   char        x_left      [LEN_SHORT] = "";
   char        x_topp      [LEN_SHORT] = "";
   char        x_wide      [LEN_SHORT] = "";
   char        x_tall      [LEN_SHORT] = "";
   /*---(defenses)-----------------------*/
   if (n <  -2)        return "(underflow)";
   if (n >= S_nwin)    return "(n/a)";
   if (n >= MAX_WINS)  return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2) {
      if (a_type == '-')  ystrlcpy (G_print, "num  ---------winid hex------   title------------------------- F T   D left topp S L wide tall Z   M   full-title------------------------------------------------------------------------------------------  Ï", LEN_HALF);
      else                ystrlcpy (G_print, "num § ---------winid § hex------ § title------------------------- § F § T § D § left § topp § S § L § wide § tall § Z § M § full-title------------------------------------------------------------------------------------------ § ", LEN_HALF);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
      return G_print;
   }
   if (n == -1) {
      if (a_type == '-')  ystrlcpy (G_print, "´··  ·············- ´········   ´····························· ´ ´   ´ ···- ···- ´ ´ ···- ···- ´   ´   ´···································································································  Ï", LEN_HALF);
      else                ystrlcpy (G_print, "´·· § ·············- § ´········ § ´····························· § ´ § ´ § ´ § ···- § ···- § ´ § ´ § ···- § ···- § ´ § ´ § ´··································································································· § ", LEN_HALF);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
      return G_print;
   }
   /*---(filler)-------------------------*/
   if (a_type == '-')  x_fil = '.';
   else                x_fil = '?';
   /*---(identification)-----------------*/
   ystrlcpy (x_num  , yconv_padn_direct (n                     ,  3, '†', x_fil, '?'), LEN_SHORT);
   ystrlcpy (x_winid, yconv_padn_direct (S_wins  [n].wi_winid  , 14, '†', x_fil, '*'), LEN_LABEL);
   ystrlcpy (x_hex  , yconv_pad_direct  (S_wins  [n].wi_hex    ,  9, '†', x_fil, '*'), LEN_TERSE);
   if (a_type == '-')  sprintf (x_temp, "%-3.3s  %-14.14s %-9.9s   ",    x_num, x_winid, x_hex);
   else                sprintf (x_temp, "%-3.3s § %-14.14s § %-9.9s § ", x_num, x_winid, x_hex);
   ystrlcpy (G_print, x_temp, LEN_HALF);
   /*---(title)--------------------------*/
   ystrlcpy (x_title, yconv_pad_direct  (S_wins  [n].wi_title  , 30, '‡', x_fil, '*'), LEN_DESC);
   if (a_type == '-')  sprintf (x_temp, "%-30.30s %c %c   ",     x_title, S_wins [n].wi_focus, S_wins [n].wi_type);
   else                sprintf (x_temp, "%-30.30s § %c § %c § ", x_title, S_wins [n].wi_focus, S_wins [n].wi_type);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(position)-----------------------*/
   ystrlcpy (x_left , yconv_4direct     (S_wins  [n].wi_left   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_TERSE);
   ystrlcpy (x_topp , yconv_4direct     (S_wins  [n].wi_topp   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_TERSE);
   ystrlcpy (x_wide , yconv_4direct     (S_wins  [n].wi_wide   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_TERSE);
   ystrlcpy (x_tall , yconv_4direct     (S_wins  [n].wi_tall   , 0.0, 4, '†', 'i', '0', '?', x_fil, '*', '0'), LEN_TERSE);
   if (a_type == '-')  sprintf (x_temp, "%1d %-4.4s %-4.4s %c %c %-4.4s %-4.4s %c   ",               S_wins [n].wi_desk, x_left, x_topp, S_wins [n].wi_scrn, S_wins [n].wi_locn, x_wide, x_tall, S_wins [n].wi_size);
   else                sprintf (x_temp, "%1d § %-4.4s § %-4.4s § %c § %c § %-4.4s § %-4.4s § %c § ", S_wins [n].wi_desk, x_left, x_topp, S_wins [n].wi_scrn, S_wins [n].wi_locn, x_wide, x_tall, S_wins [n].wi_size);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(full-title)---------------------*/
   ystrlcpy (x_title, yconv_pad_direct  (S_wins  [n].wi_title  , 100, '‡', x_fil, '*'), LEN_HUND);
   if (a_type == '-')  sprintf (x_temp, "%c   %-100.100s  Ï", S_wins [n].wi_mark, x_title);
   else                sprintf (x_temp, "%c § %-100.100s § ", S_wins [n].wi_mark, x_title);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(check for real file)------------*/
   if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
   /*---(complete)-----------------------*/
   return G_print;
}

char*  yx11_win_titles   (void)   { return yx11_win__entry ('-', -2); }
char*  yx11_win_empty    (void)   { return yx11_win__entry ('-', -1); }
char*  yx11_win_entry    (int n)  { return yx11_win__entry ('-',  n); }

char*
yx11_win_by_cur_unit   (char a_dir)
{
   short       n           =    0;
   n = S_cwin;
   S_cwin = S_uwin;
   yx11_win__search ('>', a_dir, -1, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, G_print);
   S_uwin = S_cwin;
   S_cwin  = n;
   return G_print;
}

char*
yx11_win_by_win_unit    (long a_winid)
{
   short       n           =    0;
   n = S_cwin;
   S_cwin = S_uwin;
   yx11_win__search ('w', -1, a_winid, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, G_print);
   S_uwin = S_cwin;
   S_cwin  = n;
   return G_print;
}



/*====================------------------------------------====================*/
/*===----                     data retrieval                           ----===*/
/*====================------------------------------------====================*/
static void      o___DATA____________________o (void) {;}

/*> char                                                                                                                       <* 
 *> yX11_win_where          (long a_winid, char *r_desk, int *r_left, int *r_topp, int *r_wide, int *r_tall)                   <* 
 *> {                                                                                                                          <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                <* 
 *>    char        rce         =  -10;                                                                                         <* 
 *>    short       n           =    0;                                                                                         <* 
 *>    /+---(header)-------------------------+/                                                                                <* 
 *>    DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                                                               <* 
 *>    DEBUG_DESK   yLOG_complex ("args"      , "%ld, %p, %p, %p, %p, %p", a_winid, r_desk, r_left, r_topp, r_wide, r_tall);   <* 
 *>    /+---(defaults)-----------------------+/                                                                                <* 
 *>    if (r_desk != NULL)  *r_desk = 0;                                                                                       <* 
 *>    if (r_left != NULL)  *r_left = 0;                                                                                       <* 
 *>    if (r_topp != NULL)  *r_topp = 0;                                                                                       <* 
 *>    if (r_wide != NULL)  *r_wide = 0;                                                                                       <* 
 *>    if (r_tall != NULL)  *r_tall = 0;                                                                                       <* 
 *>    /+---(find window)--------------------+/                                                                                <* 
 *>    n = yX11_win_verify (a_winid);                                                                                          <* 
 *>    --rce;  if (n < 0) {                                                                                                    <* 
 *>       DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                                       <* 
 *>       return rce;                                                                                                          <* 
 *>    }                                                                                                                       <* 
 *>    /+---(save back)-------------------+/                                                                                   <* 
 *>    if (r_desk != NULL)  *r_desk = S_wins [n].wi_desk;                                                                      <* 
 *>    if (r_left != NULL)  *r_left = S_wins [n].wi_left;                                                                      <* 
 *>    if (r_topp != NULL)  *r_topp = S_wins [n].wi_topp;                                                                      <* 
 *>    if (r_wide != NULL)  *r_wide = S_wins [n].wi_wide;                                                                      <* 
 *>    if (r_tall != NULL)  *r_tall = S_wins [n].wi_tall;                                                                      <* 
 *>    /+---(trouble)------------------------+/                                                                                <* 
 *>    DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                                               <* 
 *>    return n;                                                                                                               <* 
 *> }                                                                                                                          <*/

char*
yX11_win_where_unit     (long a_win)
{
   char        rc          =    0;
   long        x_win       =    0;
   char        d;
   int         x, y, w, t;
   char        p           [LEN_LABEL] = "";
   if (a_win == -1)  x_win = yX11_win_now ();
   else              x_win = a_win;
   rc = yX11_win_where (x_win, &d, &x, &y, &w, &t);
   sprintf (p, "%10x", x_win);
   sprintf (G_print, "X11 where        : %-12.12s  %1d  %4dx  %4dy  %4dw  %4dt", p, d, x, y, w, t);
   return G_print;
}

long
yx11_win__regex         (char *a_regex, char *r_name, int *r_count)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         i           =    0;
   char        n           =    0;
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_complex ("args"      , "%p, %p, %p", a_regex, r_name, r_count);
   /*---(prepare)------------------------*/
   if (r_name  != NULL)  ystrlcpy (r_name, "", LEN_HUND);
   if (r_count != NULL)  *r_count = 0;
   /*---(defense)------------------------*/
   --rce;  if (a_regex == NULL || strlen (a_regex) == 0) {
      DEBUG_RPTG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update)-------------------------*/
   yx11_full_refresh ('y');
   /*---(compile)------------------------*/
   rc = yREGEX_comp (a_regex);
   DEBUG_RPTG   yLOG_value   ("comp"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_RPTG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check all)----------------------*/
   --rce;  for (i = 0; i < S_nwin; ++i) {
      /*---(filter)----------------------*/
      DEBUG_DESK   yLOG_complex ("checking"  , "%d %10d %2d %s", i, S_wins [i].wi_winid, S_wins [i].wi_desk, S_wins  [i].wi_title);
      rc = yREGEX_filter (S_wins [i].wi_title);
      DEBUG_INPT   yLOG_value   ("exec"      , rc);
      if (rc <= 0)    continue;
      /*---(found)-----------------------*/
      DEBUG_DESK   yLOG_note    ("FOUND");
      ++c;
      if (c == 1) {
         if (r_name != NULL)  ystrlcpy (r_name, S_wins [n].wi_title, LEN_HUND);
         n = i;
      }
   }
   /*---(trouble)------------------------*/
   if (c <= 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (r_count != NULL)  *r_count = c;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return S_wins [n].wi_winid;
}

char
yx11_win__activate      (long a_win, char a_desk)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =  -10;
   char        x_pre       [LEN_HUND]  = "";
   char        x_suf       [LEN_HUND]  = "";
   char        x_cmd       [LEN_RECD]  = "";
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*> XRaiseWindow (YX_DISP, a_win);                                                 <*/
   /*---(prepare)------------------------*/
   sprintf (x_pre, "wmctrl -i -R %ld", a_win);
   sprintf (x_suf, "> /dev/null 2> /dev/null");
   /*---(set desktop)--------------------*/
   sprintf (x_cmd, "%s %s", x_pre, x_suf);
   DEBUG_DESK   yLOG_info    ("command"   , x_cmd);
   rc = system  (x_cmd);
   DEBUG_DESK   yLOG_value   ("system"    , rc);
   /*---(sticky)-------------------------*/
   if (a_desk == -1) {
      sprintf (x_suf, "-b add,sticky > /dev/null 2> /dev/null");
      sprintf (x_cmd, "%s %s", x_pre, x_suf);
      DEBUG_DESK   yLOG_info    ("command"   , x_cmd);
      rc = system  (x_cmd);
      DEBUG_DESK   yLOG_value   ("system"    , rc);
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_win_bring          (long a_win)
{
   char d = yX11_desk_current (NULL);
   yx11_loc_exact     (a_win, d, -1, -1, -1, -1);
   yx11_win__activate (a_win, d);
   return 0;
}

char
yX11_win_send           (long a_win, char a_desk)
{
   yx11_loc_exact (a_win, a_desk, -1, -1, -1, -1);
   return 0;
}

char
yX11_win_take           (long a_win, char a_desk)
{
   yX11_desk_goto     (a_desk);
   yx11_loc_exact     (a_win, a_desk, -1, -1, -1, -1);
   yx11_win__activate (a_win, a_desk);
   return 0;
}

char
yX11_win_goto           (long a_win)
{
   char        d           =   -1;
   yX11_win_where     (a_win, &d, NULL, NULL, NULL, NULL);
   if (d != -1)  yX11_desk_goto     (d);
   yx11_win__activate (a_win, d);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                     terminal control                         ----===*/
/*====================------------------------------------====================*/
static void      o___TERMS___________________o (void) {;}

#define   MAX_TINTS       50
static struct {
   char        abbr;
   char       *terse;
   char       *tint;
} s_tints [MAX_TINTS] = {
   { 'w', "brown"          , "0x994422"       },
   { 'r', "red"            , "0xdd0000"       },
   { 'o', "orange"         , "0x993300"       },
   { 'd', "gold"           , "0x996600"       },
   { 'y', "yellow"         , "0x999900"       },
   { 'a', "apple"          , "0x559900"       },
   { 'g', "green"          , "0x009900"       },
   { 'f', "forest"         , "0x007733"       },
   { 't', "turquoise"      , "0x006666"       },
   { 'n', "cyan"           , "0x004499"       },
   { 'b', "blue"           , "0x0000dd"       },
   { 'p', "purple"         , "0x490099"       },
   { 'e', "eggplant"       , "0x990099"       },
   { 'm', "magenta"        , "0x990049"       },
   { 'c', "crimson"        , "0x993366"       },
   { 'v', "velvet"         , "0x994499"       },
   { 's', "steel"          , "0x666666"       },
   { 'k', "black"          , "0x000000"       },
   { 'c', "clear"          , "0xffffff"       },
   /*> /+---(clears)-------------------------+/                                       <* 
    *> { 'c', 'c', "clear"          , "clear"          },                             <* 
    *> /+---(browns)-------------------------+/                                       <* 
    *> { 'e', 'w', "peru"           , "peru"           },                             <* 
    *> { 'n', 'w', "sienna"         , "sienna"         },                             <* 
    *> { 's', 'w', "salmon"         , "salmon"         },                             <* 
    *> { 'x', 'w', "chocolate"      , "chocolate"      },                             <* 
    *> { 'w', 'w', "brown"          , "brown"          },                             <* 
    *> /+---(greens)-------------------------+/                                       <* 
    *> { 'g', 'g', "green"          , "green"          },                             <* 
    *> { 'f', 'g', "forest"         , "forestgreen"    },                             <* 
    *> { 'l', 'g', "lawn"           , "lawngreen"      },                             <* 
    *> /+---(yellows)------------------------+/                                       <* 
    *> { 'y', 'y', "yellow"         , "yellow"         },                             <* 
    *> { 'd', 'y', "golden"         , "goldenrod"      },                             <* 
    *> { 'z', 'y', "orange"         , "darkorange"     },                             <* 
    *> /+---(blues)--------------------------+/                                       <* 
    *> { 'b', 'b', "blue"           , "blue"           },                             <* 
    *> { 'a', 'b', "cyan"           , "cyan"           },                             <* 
    *> { 'q', 'b', "turquoise"      , "mediumturquoise"},                             <* 
    *> { 'u', 'b', "steel"          , "steelblue"      },                             <* 
    *> /+---(reds)---------------------------+/                                       <* 
    *> { 'r', 'r', "red"            , "red"            },                             <* 
    *> { 't', 'r', "tomato"         , "tomato"         },                             <* 
    *> /+---(reds)---------------------------+/                                       <* 
    *> { 'm', 'p', "magenta"        , "magenta"        },                             <* 
    *> { 'v', 'p', "voilet"         , "voilet"         },                             <* 
    *> { 'p', 'p', "purple"         , "purple4"        },                             <* 
    *> /+---(non-trans)----------------------+/                                       <* 
    *> { 'k', 'n', "blk/grn"        , "green"          },                             <* 
    *> { 'h', 'n', "blk/yel"        , "goldenrod"      },                             <* 
    *> { 'i', 'n', "blk/red"        , "red"            },                             <* 
    *> { 'j', 'n', "blk/pur"        , "purple"         },                             <*/
   /*---(done)---------------------------*/
   {  0 ,  0 , NULL             , NULL             },
};

long
yX11_term               (char a_desk, char a_abbr, char a_scrn, char *a_color)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_pre       [LEN_HUND]  = "";
   char        x_loc       [LEN_HUND]  = "";
   char        x_suf       [LEN_HUND]  = "";
   char        x_cmd       [LEN_RECD]  = "";
   int         x, y, w, t;
   int         c           =    0;
   int         x_tries     =    0;
   long        x_id        =    0;
   int         x_len       =    0;
   int         i           =    0;
   int         n           =   -1;
   char        nd          =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   /*> rc = yx11_base_defense ();                                                     <* 
    *> DEBUG_DESK   yLOG_value   ("defense"   , rc);                                  <* 
    *> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(defense)------------------------*/
   nd = yx11_yvikeys__desktop   (a_desk);
   DEBUG_DESK   yLOG_value   ("nd"        , nd);
   --rce;  if (nd < -1) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense)------------------------*/
   x_len = strlen (a_color);
   --rce;  if (x_len == 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_info    ("a_color"   , a_color);
   for (i = 0; i < MAX_TINTS; ++i) {
      if (s_tints [i].abbr == 0)                                      break;
      if (x_len == 1)  if (s_tints [i].abbr != a_color [0])           continue;
      if (x_len >  1)  if (strcmp (s_tints [i].terse, a_color) != 0)  continue;
      n = i;
      break;
   }
   DEBUG_DESK   yLOG_value   ("n"         , n);
   --rce;  if (n < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_complex ("color"     , "%2d, %-20.20s, %s", n, s_tints [n].terse, s_tints [n].tint);
   /*---(location)-----------------------*/
   rc = yx11_loc_sizing (a_abbr, a_scrn, &x, &y, &w, &t);
   DEBUG_DESK   yLOG_value   ("location"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_complex ("place"     , "%4dx, %4dy, %4dw, %4dt", x, y, w, t);
   /*---(inventory)----------------------*/
   yx11_full_refresh ('y');
   c = S_nwin;
   /*---(command)------------------------*/
   sprintf (x_pre, "Eterm --tint %-20.20s --trans", s_tints [n].tint);
   /*> sprintf (x_loc, "--desktop %d --geometry %dx%d+%d+%d", nd, w / 6 - 2, t / 10 - 2, x, y);   <*/
   sprintf (x_loc, "--desktop %d --geometry %dx1+0+0", nd, s_tints [n].abbr);
   sprintf (x_suf, "--buttonbar 0 --scrollbar 0 > /dev/null 2> /dev/null &");
   sprintf (x_cmd, "%s %s %s", x_pre, x_loc, x_suf);
   DEBUG_DESK   yLOG_info    ("command"   , x_cmd);
   rc = system  (x_cmd);
   DEBUG_DESK   yLOG_value   ("system"    , rc);
   /*---(sleep)--------------------------*/
   while (c == S_nwin && x_tries < 10) {
      usleep (100000);  /* appears to have a update/caching delay */
      yx11_full_refresh ('y');
      ++x_tries;
   }
   --rce;  if (c == S_nwin) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_id = S_wins [S_nwin - 1].wi_winid;
   DEBUG_DESK   yLOG_value   ("x_id"      , x_id);
   /*---(place)--------------------------*/
   yX11_win_exact (x_id, nd, x, y, w, t);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return x_id;
}

char
yx11_win__ratios        (int a_c1, int a_c2, int a_c3, float *r_r1, float *r_r2)
{
   /*---(lcoals)-----------+-----+-----+-*/
   float       r1, r2;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_complex ("terse"     , "%8d c1, %8d c2, %8d c3", a_c1, a_c2, a_c3);
   if (a_c1 == 0)  a_c1 = 1;
   if (a_c2 < 10)  r1 = 0;
   else            r1 = ((float) a_c2 / (float) a_c1);
   if (a_c3 < 10)  r2 = 0;
   else            r2 = ((float) a_c3 / (float) a_c1);
   DEBUG_DESK   yLOG_complex ("ratio"     , "%4.2fr1, %4.2fr2", r1, r2);
   if (r_r1 != NULL)  *r_r1 = r1;
   if (r_r2 != NULL)  *r_r2 = r2;
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

/*>                                                                                   <* 
 *> w   w_bro·   brown                 õ994422   10044450                             <* 
 *> r   r_red·   red                   õdd0000   14483456                             <* 
 *> o   o_ora·   orange                õ993300   10040064                             <* 
 *> d   d_gol·   gold                  õ996600   10053120                             <* 
 *> y   y_yel·   yellow                õ999900   10066176                             <* 
 *>                                                                                   <* 
 *> a   a_app·   apple                 õ559900    5609728                             <* 
 *> g   g_grn·   green                 õ009900      39168                             <* 
 *> f   f_for·   forest                õ007733      30515                             <* 
 *> t   t_tur·   turquoise             õ006666      26214                             <* 
 *> n   n_cya·   cyan                  õ004499      17561                             <* 
 *>                                                                                   <* 
 *> b   b_blu·   blue                  õ0000dd        221                             <* 
 *> p   p_pur·   purple                õ490099    4784281                             <* 
 *> e   e_egg·   eggplant              õ990099   10027161                             <* 
 *> m   m_mag·   magenta               õ990049   10027081                             <* 
 *> c   c_cri·   crimson               õ993366   10040166                             <* 
 *>                                                                                   <* 
 *> v   v_vel·   velvet                õ994499   10044569                             <* 
 *> s   s_ste·   steel                 õ666666    6710886                             <* 
 *> k   k_bla·   black                 õ000000          0                             <* 
 *> x   x_cle·   clear                 õffffff   16777215                             <* 
 *>                                                                                   <*/

#define   MAX_COLORS      50
static struct {
   char       *terse;
   char       *color;
} s_colors [MAX_COLORS] = {
   /*---colorize favorite----------*/
   {  "FAV_brown"     , "õ553311" },
   {  "FAV_BROWN"     , "õcc8855" },
   {  "FAV_red"       , "õ880000" },
   {  "FAV_RED"       , "õff0000" },
   {  "FAV_green"     , "õ007e00" },
   {  "FAV_GREEN"     , "õ00cc00" },
   {  "FAV_yellow"    , "õ555500" },
   {  "FAV_YELLOW"    , "õbbbb00" },
   {  "FAV_blue"      , "õ117788" },
   {  "FAV_BLUE"      , "õ44bbdd" },
   {  "FAV_purple"    , "õ441588" },
   {  "FAV_PURPLE"    , "õ9930ee" },
   {  "FAV_gold"      , "õ773300" },
   {  "FAV_GOLD"      , "õee7700" },
   {  "FAV_crimson"   , "õ771055" },
   {  "FAV_CRIMSON"   , "õee2299" },
   /*---vga classic colors---------*/
   {  "VGA_black"     , "õ000000" },
   {  "VGA_BLACK"     , "õ404040" },
   {  "VGA_red"       , "õcd0000" },
   {  "VGA_RED"       , "õff0000" },
   {  "VGA_green"     , "õ00cd00" },
   {  "VGA_GREEN"     , "õ00ff00" },
   {  "VGA_yellow"    , "õcdcd00" },
   {  "VGA_YELLOW"    , "õffff00" },
   {  "VGA_blue"      , "õ0000cd" },
   {  "VGA_BLUE"      , "õ0000ff" },
   {  "VGA_magenta"   , "õcd00cd" },
   {  "VGA_MAGENTA"   , "õff00ff" },
   {  "VGA_cyan"      , "õ00cdcd" },
   {  "VGA_CYAN"      , "õ00ffff" },
   {  "VGA_white"     , "õfaebd7" },
   {  "VGA_WHITE"     , "õffffff" },
   /*---mega sample----------------*/
   {  "MEG_crimson"   , "õ881066" },
   {  "MEG_CRIMSON"   , "õdd20aa" },
   {  "MEG_red"       , "õ881111" },
   {  "MEG_RED"       , "õcc4545" },
   {  "MEG_green"     , "õ106e10" },
   {  "MEG_GREEN"     , "õ20cc20" },
   {  "MEG_yellow"    , "õ777700" },
   {  "MEG_YELLOW"    , "õbbbb00" },
   {  "MEG_blue"      , "õ2222ae" },
   {  "MEG_BLUE"      , "õ6644ff" },
   {  "MEG_magenta"   , "õ551099" },
   {  "MEG_MAGENTA"   , "õb030ff" },
   {  "MEG_gold"      , "õ664422" },
   {  "MEG_GOLD"      , "õff8800" },
   {  "MEG_teal"      , "õ104444" },
   {  "MEG_TEAL"      , "õ208888" },
   /*---mega sample----------------*/
   {  "---end---"     , ""        },
};

char
yx11_win__colors        (int a_red, int a_grn, int a_blu, char r_hex [LEN_TITLE])
{
   float       x_r1, x_r2;
   char        x_hex       [LEN_TERSE] = "";
   char        x_base      [LEN_LABEL] = "";
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(prepare)------------------------*/
   if (r_hex != NULL)  strcpy (r_hex, "");
   sprintf (x_hex, "õ%02x%02x%02x", a_red, a_grn, a_blu);
   DEBUG_DESK   yLOG_info    ("x_hex"     , x_hex);
   /*---(specific)-----------------------*/
   for (i = 0; i < MAX_COLORS; ++i) {
      if (strcmp (s_colors [i].terse, "---end---") == 0)  break;
      if (strcmp (s_colors [i].color, x_hex)       != 0)  continue;
      strcpy (x_base, s_colors [i].terse);
      break;
   }
   /*> if      (strcmp (x_hex, "õ553311") == 0)   strcpy (x_base, "brown");           <* 
    *> else if (strcmp (x_hex, "õcc8855") == 0)   strcpy (x_base, "BROWN");           <* 
    *> else if (strcmp (x_hex, "õ880000") == 0)   strcpy (x_base, "red");             <* 
    *> else if (strcmp (x_hex, "õff0000") == 0)   strcpy (x_base, "RED");             <* 
    *> else if (strcmp (x_hex, "õ007e00") == 0)   strcpy (x_base, "green");           <* 
    *> else if (strcmp (x_hex, "õ00cc00") == 0)   strcpy (x_base, "GREEN");           <* 
    *> else if (strcmp (x_hex, "õ555500") == 0)   strcpy (x_base, "yellow");          <* 
    *> else if (strcmp (x_hex, "õbbbb00") == 0)   strcpy (x_base, "YELLOW");          <* 
    *> else if (strcmp (x_hex, "õ117788") == 0)   strcpy (x_base, "blue");            <* 
    *> else if (strcmp (x_hex, "õ44bbdd") == 0)   strcpy (x_base, "BLUE");            <* 
    *> else if (strcmp (x_hex, "õ441588") == 0)   strcpy (x_base, "purple");          <* 
    *> else if (strcmp (x_hex, "õ9930ee") == 0)   strcpy (x_base, "PURPLE");          <* 
    *> else if (strcmp (x_hex, "õ773300") == 0)   strcpy (x_base, "gold");            <* 
    *> else if (strcmp (x_hex, "õee7700") == 0)   strcpy (x_base, "GOLD");            <* 
    *> else if (strcmp (x_hex, "õ771059") == 0)   strcpy (x_base, "crimson");         <* 
    *> else if (strcmp (x_hex, "õee2299") == 0)   strcpy (x_base, "CRIMSON");         <*/
   if (strcmp (x_base, "") != 0) {
      DEBUG_DESK   yLOG_note    (x_base);
      if (r_hex != NULL)  sprintf (r_hex, "%s  %s", x_hex, x_base);
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(all colors)---------------------*/
   yx11_win__ratios (a_red, a_grn, a_blu, &x_r1, &x_r2);
   if      (a_red <  15 && a_grn <  15 && a_blu <  15)     strcpy (x_base, "k_bla·");
   else if (a_red > 225 && a_grn > 225 && a_blu > 225)     strcpy (x_base, "x_cle·");
   else if (x_r1 > 0.80 && x_r1 < 1.20 && x_r2 > 0.80 && x_r2 < 1.20)  strcpy (x_base, "s_ste·");
   /*---(primary red)--------------------*/
   else if (a_red >= a_grn && a_red >= a_blu) {
      DEBUG_DESK   yLOG_note    ("red is the highest");
      yx11_win__ratios (a_red, a_grn, a_blu, &x_r1, &x_r2);
      if (x_r1 <  0.20) {
         if      (x_r2 <   0.20)            strcpy (x_base, "r_red·");
         else if (x_r2 <=  0.70)            strcpy (x_base, "m_mag·");
         else                               strcpy (x_base, "e_egg·");
      }
      else if (x_r2 < 0.20) {
         if      (x_r1 <   0.40)            strcpy (x_base, "o_ora·");
         else if (x_r1 <=  0.70)            strcpy (x_base, "d_gol·");
         else                               strcpy (x_base, "y_yel·");
      }
      else {
         if (x_r1 >= x_r2)                  strcpy (x_base, "w_bro·");
         else {
            if (x_r2 >= 0.80)               strcpy (x_base, "v_vel·");
            else                            strcpy (x_base, "c_cri·");
         }
      }
   }
   /*---(primary green)------------------*/
   /*
    *> a   a_app·   apple                 õ559900    5609728                             <* 
    *> g   g_grn·   green                 õ009900      39168                             <* 
    *> f   f_for·   forest                õ007733      30515                             <* 
    *> t   t_tur·   turquoise             õ006666      26214                             <* 
    */
   else if (a_grn > a_red && a_grn >= a_blu) {
      DEBUG_DESK   yLOG_note    ("green is the highest");
      yx11_win__ratios (a_grn, a_red, a_blu, &x_r1, &x_r2);
      if (x_r1 <  0.20) {
         if      (x_r2 <   0.20)            strcpy (x_base, "g_gre·");
         else if (x_r2 <=  0.70)            strcpy (x_base, "f_for·");
         else                               strcpy (x_base, "t_tur·");
      }
      else if (x_r2 < 0.20) {
         strcpy (x_base, "a_app·");
      }
   }
   /*---(primary blue)-------------------*/
   /*
    *> n   n_cya·   cyan                  õ004499      17561                             <* 
    *> b   b_blu·   blue                  õ0000dd        221                             <* 
    *> p   p_pur·   purple                õ490099    4784281                             <* 
    */
   else if (a_blu > a_red && a_blu > a_grn) {
      DEBUG_DESK   yLOG_note    ("blue is the highest");
      yx11_win__ratios (a_blu, a_red, a_grn, &x_r1, &x_r2);
      if (x_r1 <  0.20) {
         if      (x_r2 <   0.20)            strcpy (x_base, "b_blu·");
         else                               strcpy (x_base, "n_cya·");
      }
      else if (x_r2 < 0.20) {
         strcpy (x_base, "p_pur·");
      }
   }
   /*---(save-back)----------------------*/
   DEBUG_DESK   yLOG_note    (x_base);
   if (r_hex != NULL)  sprintf (r_hex, "%s  %s", x_hex, x_base);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_win__grabc         (long a_win, short x_left, short x_topp, char a_type, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   char        rce         =  -10;
   char        x_tries     =    0;
   XImage     *x_image     = NULL;
   XColor      x_color;
   XWindowAttributes x_attr;
   int         x_status    =   -1;
   int         r, g, b;
   char        x_hex       [LEN_LABEL] = "";
   char        x_final     [LEN_LABEL] = "";
   float       c           = 256.0 / 65536.0;
   float       r1, r2;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_complex ("a_args"    , "%-10.10x, %x, %c, %4dx, %4dy", YX_DISP, a_win, a_type, x, y);
   /*---(default)------------------------*/
   if (r_hex != NULL)  strcpy (r_hex, "");
   if (r_red != NULL)  *r_red = 0;
   if (r_grn != NULL)  *r_grn = 0;
   if (r_blu != NULL)  *r_blu = 0;
   /*---(adjust)-------------------------*/
   if (a_type == 'c') {
      x = 5 + (6  * x);
      y = 5 + (10 * y);
      DEBUG_DESK   yLOG_complex ("pos_fix"   , "%4dx, %4dy", x, y);
   }
   x += x_left;
   y += x_topp;
   /*---(window)-------------------------*/
   if (a_win <= 0) a_win = XRootWindow (YX_DISP, XDefaultScreen(YX_DISP));
   /*---(get pixel)----------------------*/
   while (x_image == NULL && x_tries < 3) {
      x_image = XGetImage (YX_DISP, a_win, x, y, 1, 1, AllPlanes, ZPixmap);
      DEBUG_DESK   yLOG_point   ("x_image"   , x_image);
      ++x_tries;
   }
   --rce;  if (x_image == NULL) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_color.pixel = XGetPixel (x_image, 0, 0);
   XDestroyImage (x_image);
   x_status = XGetWindowAttributes (YX_DISP, a_win, &x_attr);
   --rce;  if (x_status == False) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (x_attr.map_state != IsViewable) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   XQueryColor (YX_DISP, x_attr.colormap, &x_color);
   /*> sprintf (x_hex, "õ%04x%04x%04x", x_color, x_color.red, x_color.green, x_color.blue);   <*/
   /*> DEBUG_DESK   yLOG_complex ("full"      , "%8dr, %8dg, %8db, %s", x_color.red, x_color.green, x_color.blue, x_hex);   <*/
   r = (x_color.red   >> 8);
   g = (x_color.green >> 8);
   b = (x_color.blue  >> 8);
   sprintf (x_hex, "õ%02x%02x%02x", r, g, b);
   /*> DEBUG_DESK   yLOG_complex ("terse"     , "%8dr, %8dg, %8db, %s", r, g, b, x_hex);   <*/
   /*> r = x_color.red   * c;                                                         <* 
    *> g = x_color.green * c;                                                         <* 
    *> b = x_color.blue  * c;                                                         <* 
    *> sprintf (x_hex, "õ%02x%02x%02x", r, g, b);                                     <*/
   DEBUG_DESK   yLOG_complex ("terse"     , "%8dr, %8dg, %8db, %s", r, g, b, x_hex);
   /*---(DEBUGING)-----------------------*/
   yx11_win__colors (r, g, b, x_final);
   /*---(save-back)----------------------*/
   if (r_hex != NULL)  ystrlcpy  (r_hex, x_final, LEN_TITLE);
   if (r_red != NULL)  *r_red = r;
   if (r_grn != NULL)  *r_grn = g;
   if (r_blu != NULL)  *r_blu = b;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_win_grabc          (long a_win, char a_type, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   return yX11_win__grabc (a_win, 0, 0, a_type, x, y, r_hex, r_red, r_grn, r_blu);
}

char
yX11_root_grabc         (short x_left, short x_topp, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   return yX11_win__grabc (0, x_left, x_topp, '-', x, y, r_hex, r_red, r_grn, r_blu);
}


/*====================------------------------------------====================*/
/*===----                    unit testing accessor                     ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;}

char*            /* [------] unit test accessor ------------------------------*/
yX11__unit_win          (char *a_question, long a_num)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0; 
   char        s           [LEN_RECD]  = "";
   int         n           =    0;
   /*---(initialize)---------------------*/
   ystrlcpy (unit_answer, "WIN unit         : unknown request", LEN_RECD);
   yx11_full_refresh ('y');
   /*---(string testing)-----------------*/
   if      (strncmp (a_question, "count"     , 20)  == 0) {
      snprintf (unit_answer, LEN_RECD, "WIN  count       : %d", S_nwin);
   }
   else if (strncmp (a_question, "entry"     , 20)  == 0) {
      if (a_num >= 0 && a_num < S_nwin) {
         sprintf (s, "%2d[%-.20s]", strlen (S_wins [a_num].wi_title), S_wins [a_num].wi_title);
         snprintf (unit_answer, LEN_RECD, "WIN  entry   (%2d): %-10d %c %2d %-24.24s %4dx %4dy %4dw %4dt", a_num, S_wins [a_num].wi_winid, S_wins [a_num].wi_focus, S_wins [a_num].wi_desk, s, S_wins [a_num].wi_left, S_wins [a_num].wi_topp, S_wins [a_num].wi_wide, S_wins [a_num].wi_tall);
      } else {
         snprintf (unit_answer, LEN_RECD, "WIN  entry   (--): -          -  -  -[]                        -x    -y    -w    -t");
      }
   }
   else if (strncmp (a_question, "where"     , 20)  == 0) {
      n = yX11_win_verify (a_num);
      if (n >= 0) {
         sprintf (s, "%2d[%-.20s]", strlen (S_wins [n].wi_title), S_wins [n].wi_title);
         snprintf (unit_answer, LEN_RECD, "WIN  where       : %-10d %c %2d %-24.24s %4dx %4dy %4dw %4dt", S_wins [n].wi_winid, S_wins [n].wi_focus, S_wins [n].wi_desk, s, S_wins [n].wi_left, S_wins [n].wi_topp, S_wins [n].wi_wide, S_wins [n].wi_tall);
      } else {
         snprintf (unit_answer, LEN_RECD, "WIN  where       : -          -  -  -[]                        -x    -y    -w    -t");
      }
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}



