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
   /*---(reference)---------*/
   char        de_num;                      /* desktop sequence de_num            */
   /*---(key data)----------*/
   char        de_label     [LEN_LABEL];    /* english label for desktop      */
   char        de_curr;                     /* is this the current desktop?   */
   /*---(position)----------*/
   short       de_wide;                     /* desktop height                 */
   short       de_tall;                     /* desktop height                 */
   char        de_nwin;                     /* count of windows on desktop    */
   /*---(internal)----------*/
   char        de_mark;                     /* used when iterating            */
   char        de_update;                   /* to find closed/old windows     */
   /*---(done)--------------*/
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
      S_desks [i].de_label [0] = '\0';
      S_desks [i].de_curr      = '´';
      S_desks [i].de_wide      = -1;
      S_desks [i].de_tall      = -1;
      S_desks [i].de_nwin      =  0;
      S_desks [i].de_mark      = '´';
      S_desks [i].de_update    = '´';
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
   int         l           =    0;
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
   --rce;  while (p != NULL) {
      /*---(prepare)---------------------*/
      DEBUG_DESK   yLOG_info    ("p"         , p);
      ++c;
      /*---(convert)---------------------*/
      switch (c) {
      case 1  :  /*····················· desktop num */
         x_val = atoi (p);
         DEBUG_DESK   yLOG_value   ("x_val"     , x_val);
         if (x_val < 0 || x_val > 7) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         n = yX11_desk_verify (x_val);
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
         if (t == NULL) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         t [0] = '\0';
         ++t;
         DEBUG_DESK   yLOG_info    ("p"         , p);
         x_wide = atoi (p);
         DEBUG_DESK   yLOG_value   ("x_wide"    , x_wide);
         if (x_wide <= 100 || x_wide > 10000) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         DEBUG_DESK   yLOG_info    ("t"         , t);
         if (t == NULL) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         x_tall = atoi (t);
         DEBUG_DESK   yLOG_value   ("x_tall"    , x_tall);
         if (x_tall <= 100 || x_tall > 10000) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         break;
      case 10 :
         ystrltrim (p, ySTR_BOTH, LEN_RECD);
         l = strlen (p);
         DEBUG_DESK   yLOG_value   ("l"         , l);
         if (l <= 0) {
            DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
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
   /*> yx11_desk_purge ();                                                            <*/
   /*---(generate data)------------------*/
   if (a_real == 'y') {
      ystrlcpy (x_file, YX_DESKTOPS, LEN_HUND);
      snprintf (x_cmd , LEN_HUND, "chmod 0666 %s  > /dev/null  2>&1", x_file);
      system   (x_cmd);
      snprintf (x_cmd , LEN_HUND, "wmctrl -d    > %s  2> /dev/null" , x_file);
      system   (x_cmd);
   } else {
      ystrlcpy (x_file, YX_UDESKTOPS, LEN_HUND);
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
      DEBUG_DESK   yLOG_complex ("x_recd"    , "%d) %2d[%s]", S_ndesk, x_len, x_recd);
      /*---(parse)-----------------------*/
      rc = yx11_desk__parse (x_recd);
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



/*====================------------------------------------====================*/
/*===----                    searching and finding                     ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

char   yX11_desk_count   (void)  { return S_ndesk; }

char
yx11_desk__search       (char a_type, char a_dir, char a_desk, char a_regex [LEN_HUND], char *r_desk, char r_label [LEN_LABEL], char *r_curr, short *r_wide, short *r_tall, char *r_nwin, char *r_count, char d_entry [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =   -1;
   int         i           =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_desk  != NULL)  *r_desk  = -1;
   if (r_label != NULL)  strcpy (r_label, "");
   if (r_curr  != NULL)  *r_curr  = '·';
   if (r_wide  != NULL)  *r_wide  =  -1;
   if (r_tall  != NULL)  *r_tall  =  -1;
   if (r_nwin  != NULL)  *r_nwin  =   0;
   if (r_count != NULL)  *r_count =   0;
   if (d_entry != NULL)  strcpy (d_entry, "");
   /*---(quick-out)----------------------*/
   DEBUG_DESK   yLOG_value   ("S_ndesk"   , S_ndesk);
   --rce;  if (S_ndesk == 0) {
      if (d_entry != NULL) strcpy (d_entry, "(empty)");
      DEBUG_DESK    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_char    ("a_type"    , a_type);
   /*---(cursoring)----------------------*/
   --rce;  if (a_type == '>') {
      DEBUG_DESK   yLOG_char    ("a_dir"     , a_dir);
      n = S_cdesk;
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
         n = S_ndesk - 1;   break;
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
         for (; n < S_ndesk; ++n)  { if (S_desks [n].de_mark == '°')  break; }
         break;
      case YDLST_MPREV :
         DEBUG_CONF    yLOG_note    ("go to prev filtered");
         for (; n >= 0; --n)       { if (S_desks [n].de_mark == '°')  break; } 
         break;
      case YDLST_MNEXT :
         DEBUG_CONF    yLOG_note    ("go to next filtered");
         for (; n < S_ndesk; ++n)  { if (S_desks [n].de_mark == '°')  break; }
         break;
      case YDLST_MTAIL :
         DEBUG_CONF    yLOG_note    ("go to last filtered");
         for (; n >= 0; --n)       { if (S_desks [n].de_mark == '°')  break; }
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
      if (n >= MAX_DESK) {
         DEBUG_CONF    yLOG_note    ("attempted to go after max");
         if (d_entry != NULL) strcpy (d_entry, "(overrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (n >= S_ndesk) {
         DEBUG_CONF    yLOG_note    ("attempted to go after tail");
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(by window id)-------------------*/
   else if (a_type != 0 && strchr ("dR°", a_type) != NULL) {
      DEBUG_CONF   yLOG_value   ("a_desk"    , a_desk);
      /*---(compile)------------------------*/
      if (a_type == 'R') {
         /*---(clear active markers)-----------*/
         for (i = 0; i < S_ndesk; ++i)  S_desks [i].de_mark  = '´';
         /*---(check for clear-only)-----------*/
         DEBUG_RPTG   yLOG_point   ("a_regex"   , a_regex);
         if (a_regex == NULL || a_regex [0] == '\0') {
            DEBUG_RPTG   yLOG_note    ("request to clear regex marks");
            if (r_desk  != NULL)  *r_desk  = S_cdesk;
            DEBUG_RPTG   yLOG_exit    (__FUNCTION__);
            return S_cdesk;
         }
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
      for (i = 0; i < S_ndesk; ++i) {
         /*---(filter)-------------------*/
         if (a_type == 'd' && S_desks [i].de_num  != a_desk)  continue;
         if (a_type == '°' && S_desks [i].de_curr != '°')     continue;
         /*---(regex)--------------------*/
         if (a_type == 'R') {
            rc = yREGEX_filter (S_desks [i].de_label);
            DEBUG_RPTG   yLOG_value   ("regex"     , rc);
            if (rc != 1)  continue;
            S_desks [i].de_mark  = '°';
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
   S_cdesk  = n;
   DEBUG_CONF    yLOG_value   ("S_cdesk"   , S_cdesk);
   /*---(save-back)----------------------*/
   if (r_desk  != NULL)  *r_desk  = S_desks [n].de_num;
   if (r_label != NULL)  ystrlcpy (r_label, S_desks [n].de_label, LEN_LABEL);
   if (r_curr  != NULL)  *r_curr  = S_desks [n].de_curr;
   if (r_wide  != NULL)  *r_wide  = S_desks [n].de_wide;
   if (r_tall  != NULL)  *r_tall  = S_desks [n].de_tall;
   if (r_nwin  != NULL)  *r_nwin  = S_desks [n].de_nwin;
   if (r_count != NULL)  *r_count = c;
   if (d_entry != NULL)  ystrlcpy (d_entry, yx11_desk_entry (n) , LEN_HUND);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return n;
}

char
yX11_desk_by_cursor     (char a_dir, char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND])
{
   return yx11_desk__search ('>', a_dir, -1, NULL, r_desk, r_label, NULL, r_wide, r_tall,  r_nwin, NULL, d_entry);
}

char
yX11_desk_by_number     (char a_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND])
{
   return yx11_desk__search ('d', -1, a_desk, NULL, NULL, r_label, NULL, r_wide, r_tall,  r_nwin, NULL, d_entry);
}

char
yX11_desk_by_regex      (char a_regex [LEN_HUND], char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND])
{
   return yx11_desk__search ('R', -1, -1, a_regex, r_desk, r_label, NULL, r_wide, r_tall,  r_nwin, NULL, d_entry);
}

char
yX11_desk_whoami        (char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND])
{
   return yx11_desk__search ('°', -1, -1, NULL, r_desk, r_label, NULL, r_wide, r_tall,  r_nwin, NULL, d_entry);
}

char
yX11_desk_verify        (char a_desk)
{
   return yx11_desk__search ('d', -1, a_desk, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
}



/*====================------------------------------------====================*/
/*===----                       desktop actions                        ----===*/
/*====================------------------------------------====================*/
static void      o___ACTIONS_________________o (void) {;}

char
yx11_desk__change       (char a_desk)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_old       =    0;
   char        x_cmd       [LEN_HUND]  = "";
   char        x_new       =   -1;
   char        x_tries     =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_value   ("a_desk"    , a_desk);
   --rce;  if (a_desk < 0 || a_desk > S_ndesk) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   rc = yX11_desk_whoami  (&x_old, NULL, NULL, NULL, NULL, NULL);
   DEBUG_DESK   yLOG_value   ("x_old"     , x_old);
   --rce;  if (rc < 0) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(quick-out)----------------------*/
   --rce;  if (a_desk == x_old) {
      DEBUG_CONF    yLOG_note    ("already there");
      DEBUG_CONF    yLOG_exit    (__FUNCTION__);
      return x_old;
   }
   /*---(request change)--------------*/
   sprintf (x_cmd, "wmctrl -i -s %d", a_desk);
   DEBUG_DESK   yLOG_info    ("x_cmd"     , x_cmd);
   rc = system (x_cmd);
   DEBUG_DESK   yLOG_value   ("system"    , rc);
   /*---(monitor)---------------------*/
   --rce;  while (x_new != a_desk && x_tries < 10) {
      /*---(brief pause)--------------*/
      usleep (100000);  /* appears to have a update/caching delay */
      ++x_tries;
      /*---(re-inventory)-------------*/
      rc = yx11_desk_inventory ('y');
      DEBUG_DESK   yLOG_value   ("refresh"   , rc);
      if (rc < 0) {
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(check active)-------------*/
      rc = yX11_desk_whoami  (&x_new, NULL, NULL, NULL, NULL, NULL);
      DEBUG_DESK   yLOG_value   ("whoami"    , rc);
      if (rc < 0) {
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_DESK   yLOG_value   ("x_new"     , x_new);
      /*---(done)---------------------*/
   }
   /*---(check for trouble)--------------*/
   --rce;  if (x_tries >= 10) {
      DEBUG_CONF    yLOG_note    ("never verified change");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update active window)-----------*/
   rc = yx11_win_get_active ('y');
   DEBUG_DESK   yLOG_value   ("active"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return x_new;
}

char
yX11_desk_cursor        (char a_dir)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_desk      =    0;
   rc = yX11_desk_by_cursor (a_dir, &x_desk, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (rc < 0) return rce;
   rc = yx11_desk__change (x_desk);
   --rce;  if (rc < 0) return rce;
   return rc;
}

char
yX11_desk_goto          (char a_desk)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   rc = yx11_desk__change (a_desk);
   --rce;  if (rc < 0) return rce;
   return rc;
}

char
yX11_desk_regex         (char a_regex [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_desk      =    0;
   rc = yX11_desk_by_regex (a_regex, &x_desk, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (rc < 0) return rce;
   rc = yx11_desk__change (x_desk);
   --rce;  if (rc < 0) return rce;
   return rc;
}

/*> char                                                                                   <* 
 *> yx11_desktop__cursor    (char a_action, char a_move, char *r_name)                     <* 
 *> {                                                                                      <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                            <* 
 *>    char        rce         =  -10;                                                     <* 
 *>    char        rc          =    0;                                                     <* 
 *>    char        t           [LEN_HUND]  = "";                                           <* 
 *>    char        x_orig      [LEN_LABEL] = "";                                           <* 
 *>    char        o           =    0;                                                     <* 
 *>    static char n           =    0;                                                     <* 
 *>    char        m           =   -1;                                                     <* 
 *>    char        x_tries     =    0;                                                     <* 
 *>    /+---(header)-------------------------+/                                            <* 
 *>    DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                           <* 
 *>    DEBUG_DESK   yLOG_complex ("args"      , "%c, %d, %p", a_action, a_move, r_name);   <* 
 *>    /+---(prepare)------------------------+/                                            <* 
 *>    if (r_name != NULL)  ystrlcpy (r_name, "", LEN_LABEL);                              <* 
 *>    yX11_desk_whoami  (&o, x_orig, NULL, NULL, NULL, NULL);                             <* 
 *>    if (a_action == 'y')  n = o;                                                        <* 
 *>    DEBUG_DESK   yLOG_value   ("current"   , n);                                        <* 
 *>    /+---(defense)------------------------+/                                            <* 
 *>    DEBUG_DESK   yLOG_value   ("S_ndesk"   , S_ndesk);                                  <* 
 *>    --rce;  if (n < 0 || S_ndesk == 0) {                                                <* 
 *>       DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                   <* 
 *>       return rce;                                                                      <* 
 *>    }                                                                                   <* 
 *>    /+---(direct move)--------------------+/                                            <* 
 *>    --rce;  if (a_move >= 0 && a_move <= 9) {                                           <* 
 *>       DEBUG_DESK   yLOG_note    ("move by reference");                                 <* 
 *>       n = a_move;                                                                      <* 
 *>    }                                                                                   <* 
 *>    else if (a_move >= '0' && a_move <= '9') {                                          <* 
 *>       DEBUG_DESK   yLOG_note    ("move by reference");                                 <* 
 *>       n = a_move - '0';                                                                <* 
 *>    }                                                                                   <* 
 *>    /+---(cursoring)----------------------+/                                            <* 
 *>    else {                                                                              <* 
 *>       switch (a_move) {                                                                <* 
 *>       case YDLST_HEAD :                                                                <* 
 *>          DEBUG_DESK   yLOG_note    ("move to first");                                  <* 
 *>          n = 0;                                                                        <* 
 *>          break;                                                                        <* 
 *>       case YDLST_NEXT :  case 'k' :                                                    <* 
 *>          DEBUG_DESK   yLOG_note    ("move to next");                                   <* 
 *>          ++n;                                                                          <* 
 *>          break;                                                                        <* 
 *>       case YDLST_CURR :                                                                <* 
 *>          DEBUG_DESK   yLOG_note    ("move to current");                                <* 
 *>          break;                                                                        <* 
 *>       case YDLST_PREV :  case 'b' :                                                    <* 
 *>          DEBUG_DESK   yLOG_note    ("move to previous");                               <* 
 *>          --n;                                                                          <* 
 *>          break;                                                                        <* 
 *>       case YDLST_TAIL :                                                                <* 
 *>          DEBUG_DESK   yLOG_note    ("move to last");                                   <* 
 *>          n = S_ndesk - 1;                                                              <* 
 *>          break;                                                                        <* 
 *>       default  :                                                                       <* 
 *>          DEBUG_DESK   yLOG_note    ("move not understood");                            <* 
 *>          DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                <* 
 *>          return rce;                                                                   <* 
 *>       }                                                                                <* 
 *>    }                                                                                   <* 
 *>    /+---(range checking)-----------------+/                                            <* 
 *>    DEBUG_DESK   yLOG_value   ("requested" , n);                                        <* 
 *>    --rce;  if (n < 0) {                                                                <* 
 *>       DEBUG_DESK   yLOG_note    ("before start, updated to head");                     <* 
 *>       n = 0;                                                                           <* 
 *>       DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                   <* 
 *>       return rce;                                                                      <* 
 *>    }                                                                                   <* 
*>    --rce;  if (n >= S_ndesk) {                                                         <* 
   *>       DEBUG_DESK   yLOG_note    ("before after end, updated to tail");                 <* 
      *>       n = S_ndesk - 1;                                                                 <* 
      *>       DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                   <* 
      *>       return rce;                                                                      <* 
      *>    }                                                                                   <* 
      *>    /+---(change desktop)-----------------+/                                            <* 
      *>    if (a_action == 'y') {                                                              <* 
         *>       /+---(shortcut for no move)--------+/                                            <* 
            *>       if (n == o) {                                                                    <* 
               *>          if (r_name != NULL)  ystrlcpy (r_name, x_orig, LEN_LABEL);                    <* 
                  *>          DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                     <* 
                  *>          return o;                                                                     <* 
                  *>       }                                                                                <* 
                  *>       /+---(handle changes)--------------+/                                            <* 
                  *>       sprintf (t, "wmctrl -i -s %d", n);                                               <* 
                  *>       DEBUG_DESK   yLOG_info    ("t"         , t);                                     <* 
                  *>       rc = system (t);                                                                 <* 
                  *>       DEBUG_DESK   yLOG_value   ("system"    , rc);                                    <* 
                  *>       while (m != n && x_tries < 10) {                                                 <* 
                     *>          yX11_desk_whoami  (&m, r_name, NULL, NULL, NULL, NULL);                       <* 
                        *>          if (n == m)  break;                                                           <* 
                        *>          usleep (100000);  /+ appears to have a update/caching delay +/                <* 
                        *>          ++x_tries;                                                                    <* 
                        *>       }                                                                                <* 
                        *>       /+---(update current)-----------------+/                                         <* 
                        *>       DEBUG_DESK   yLOG_value   ("current"   , n);                                     <* 
                        *>    } else {                                                                            <* 
                           *>       if (r_name != NULL)  ystrlcpy (r_name, S_desks [n].de_label, LEN_LABEL);         <* 
                              *>    }                                                                                   <* 
                              *>    /+---(complete)-----------------------+/                                            <* 
                              *>    DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                           <* 
                              *>    return n;                                                                           <* 
                              *> }                                                                                      <*/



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
   yX11_desk_whoami  (&o, x_orig, NULL, NULL, NULL, NULL);
   n = 0;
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
   char        rce         =  -10;
   char        x_fil       =  '.';
   char        x_num       [LEN_SHORT] = "";
   char        x_label     [LEN_TITLE] = "";
   char        x_wide      [LEN_SHORT] = "";
   char        x_tall      [LEN_SHORT] = "";
   char        x_nwin      [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_char    ("a_type"    , a_type);
   /*---(defenses)-----------------------*/
   DEBUG_DESK   yLOG_value   ("n"         , n);
   --rce;  if (n <  -2) {
      DEBUG_DESK    yLOG_exitr   (__FUNCTION__, rce);
      return "(underflow)";
   }
   DEBUG_DESK   yLOG_value   ("S_ndesk"   , S_ndesk);
   --rce;  if (n >= S_ndesk) {
      DEBUG_DESK    yLOG_exitr   (__FUNCTION__, rce);
      return "(n/a)";
   }
   DEBUG_DESK   yLOG_value   ("MAX_DESK"  , MAX_DESK);
   --rce;  if (n >= MAX_DESK) {
      DEBUG_DESK    yLOG_exitr   (__FUNCTION__, rce);
      return "(overflow)";
   }
   /*---(helpers)------------------------*/
   if (n == -2) {
      DEBUG_DESK   yLOG_note    ("show titles");
      if (a_type == '-')  ystrlcpy  (G_print, "nu  label---------------   C   wide tall   nw   M U  Ï", LEN_HUND);
      else                ystrlcpy  (G_print, "nu § label--------------- § C § wide § tall § nw § M § U § ", LEN_HUND);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
      return G_print;
   }
   if (n == -1) {
      DEBUG_DESK   yLOG_note    ("show empyt");
      if (a_type == '-')  ystrlcpy  (G_print, "·-  ´···················   ´   ···- ···-   ·-   ´ ´  Ï", LEN_HUND);
      else                ystrlcpy  (G_print, "·- § ´··················· § ´ § ···- §···- § ·- § ´ § ´ § ", LEN_HUND);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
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
   if (a_type == '-')  sprintf (G_print, "%-2.2s  %-20.20s   %c   %-4.4s %-4.4s   %-2.2s   %c %c  Ï",      x_num, x_label, S_desks [n].de_curr, x_wide, x_tall, x_nwin, S_desks [n].de_mark, S_desks [n].de_update);
   else                sprintf (G_print, "%-2.2s § %-20.20s § %c § %-4.4s § %-4.4s § %-2.2s § %c § %c § ", x_num, x_label, S_desks [n].de_curr, x_wide, x_tall, x_nwin, S_desks [n].de_mark, S_desks [n].de_update);
   DEBUG_DESK   yLOG_info    ("G_print"   , G_print);
   /*---(check for real file)------------*/
   if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HUND);
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return G_print;
}

char*  yx11_desk_titles   (void)   { return yx11_desk__entry ('-', -2); }
char*  yx11_desk_empty    (void)   { return yx11_desk__entry ('-', -1); }
char*  yx11_desk_entry    (char n) { return yx11_desk__entry ('-',  n); }

char*
yx11_desk_by_cur_unit   (char a_dir)
{
   short       n           =    0;
   n = S_cdesk;
   S_cdesk = S_udesk;
   yx11_desk__search ('>', a_dir, -1, NULL, NULL, NULL, NULL, NULL, NULL,  NULL, NULL, G_print);
   S_udesk = S_cdesk;
   S_cdesk  = n;
   return G_print;
}

char*
yx11_desk_by_num_unit   (char a_desk)
{
   short       n           =    0;
   n = S_cdesk;
   S_cdesk = S_udesk;
   yx11_desk__search ('d', -1, a_desk, NULL, NULL, NULL, NULL, NULL, NULL,  NULL, NULL, G_print);
   S_udesk = S_cdesk;
   S_cdesk  = n;
   return G_print;
}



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


