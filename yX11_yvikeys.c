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



#define    MAX_SHORT   50
typedef struct cSHORT tSHORT;
static struct cSHORT {
   uchar       abbr;
   long        id;
};
static tSHORT  s_shorts    [MAX_SHORT];
int            s_nshort    = 0;  /* public to assist unit testing    */



char
yx11_yvikeys_purge      (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(initialize)---------------------*/
   s_nshort = 0;
   for (i = 0; i < MAX_SHORT; ++i) {
      s_shorts [i].abbr      = '-';
      s_shorts [i].id        = -1;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yx11_yvikeys_valid      (uchar a_abbr)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   uchar      *x_valid     = ".*abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789èéêëìíîïðñòóôõö÷øùúûüýþÿ";
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_schar   (a_abbr);
   --rce;  if (a_abbr == 0 || strchr (x_valid, a_abbr) == NULL) {
      DEBUG_DESK   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}

long
yx11_yvikeys_exists     (uchar a_abbr)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   long        x_winid       =   -1;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   DEBUG_DESK   yLOG_schar   (a_abbr);
   /*---(quick)--------------------------*/
   if (a_abbr == '*') {
      DEBUG_DESK   yLOG_snote   ("host");
      x_winid = YX_BASE;
      DEBUG_DESK   yLOG_sint    (x_winid);
      DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
      return x_winid;
   }
   if (a_abbr == '.') {
      DEBUG_DESK   yLOG_snote   ("current");
      yX11_win_whoami (&x_winid, NULL, NULL, NULL, NULL, NULL);
      DEBUG_DESK   yLOG_sint    (x_winid);
      DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
      return x_winid;
   }
   /*---(walk entries)-------------------*/
   DEBUG_DESK   yLOG_sint    (s_nshort);
   --rce;  for (i = 0; i < s_nshort; ++i) {
      if (s_shorts [i].abbr != a_abbr)  continue;
      DEBUG_DESK   yLOG_sint    (s_shorts [i].id);
      DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
      return s_shorts [i].id;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexitr  (__FUNCTION__, rce);
   return rce;
}

char
yx11_yvikeys_addshort   (uchar a_abbr, long a_win)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_sint    (s_nshort);
   DEBUG_DESK   yLOG_sint    (s_nshort);
   --rce;  if (s_nshort >= MAX_SHORT) {
      DEBUG_DESK   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(add)----------------------------*/
   s_shorts [s_nshort].abbr = a_abbr;
   s_shorts [s_nshort].id   = a_win;
   ++s_nshort;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      yvikeys helpers                         ----===*/
/*====================------------------------------------====================*/
static void      o___YVIKEYS_________________o (void) {;}

char
yX11_yvikeys_name       (uchar *a_string)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         x_len       =    0;
   long        x_winid     =   -1;
   uchar       x_abbr      =  '-';
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_point   ("a_string"  , a_string);
   --rce;  if (a_string == NULL || strlen (a_string) < 3) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DESK   yLOG_info    ("a_string"  , a_string);
   /*---(abbrev)-------------------------*/
   x_abbr = a_string [0];
   DEBUG_DESK   yLOG_char    ("x_abbr"    , x_abbr);
   rc = yx11_yvikeys_valid (x_abbr);
   DEBUG_DESK   yLOG_value   ("valid"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(exists)-------------------------*/
   c = yX11_win_by_regex       (a_string + 2, &x_winid, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   DEBUG_DESK   yLOG_value   ("x_winid"   , x_winid);
   DEBUG_DESK   yLOG_value   ("c"         , c);
   --rce;  if (x_winid < 0 || c != 1) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(add)----------------------------*/
   rc = yx11_yvikeys_addshort (x_abbr, x_winid);
   DEBUG_DESK   yLOG_value   ("addshort"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_yvikeys_term       (uchar *a_string)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid       =   -1;
   uchar       x_abbr      =  '-';
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   x_abbr = a_string [0];
   DEBUG_DESK   yLOG_char    ("x_abbr"    , x_abbr);
   rc = yx11_yvikeys_valid (x_abbr);
   DEBUG_DESK   yLOG_value   ("valid"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(exists)-------------------------*/
   x_winid = yx11_yvikeys_exists (x_abbr);
   DEBUG_DESK   yLOG_value   ("exists"    , x_winid);
   --rce;  if (x_winid >= 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create)-------------------------*/
   DEBUG_DESK   yLOG_complex ("parts"     , "desk %d, size %c, scrn %c, color %s", a_string [2] - '0', a_string [4], a_string [6], a_string + 8);
   x_winid = yX11_term (a_string [2], a_string [4], a_string [6], a_string + 8);
   DEBUG_DESK   yLOG_value   ("term"      , x_winid);
   --rce;  if (x_winid < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(add)----------------------------*/
   rc = yx11_yvikeys_addshort (x_abbr, x_winid);
   DEBUG_DESK   yLOG_value   ("addshort"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yx11_yvikeys__sendkeys   (char a_mode, uchar *a_string)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid       =   -1;
   uchar       x_abbr      =  '-';
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   x_abbr = a_string [0];
   DEBUG_DESK   yLOG_char    ("x_abbr"    , x_abbr);
   rc = yx11_yvikeys_valid (x_abbr);
   DEBUG_DESK   yLOG_value   ("valid"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(exists)-------------------------*/
   x_winid = yx11_yvikeys_exists (x_abbr);
   DEBUG_DESK   yLOG_value   ("exists"    , x_winid);
   --rce;  if (x_winid < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create)-------------------------*/
   DEBUG_DESK   yLOG_char    ("a_mode"    , a_mode);
   DEBUG_DESK   yLOG_info    ("keys"      , a_string + 2);
   if (a_mode == 'b')  rc = yX11_keys_blitz (x_winid, a_string + 2);
   else                rc = yX11_keys_send  (x_winid, a_string + 2);
   DEBUG_DESK   yLOG_value   ("sendkeys"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_yvikeys_sendkeys   (uchar *a_string)
{
   return yx11_yvikeys__sendkeys ('-', a_string);
}

char
yX11_yvikeys_blitzkeys  (uchar *a_string)
{
   return yx11_yvikeys__sendkeys ('b', a_string);
}

char
yx11_yvikeys__desktop   (char a_desk)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        o           =    0;
   char        x_ndesk     =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   DEBUG_DESK   yLOG_value   ("a_desk"    , a_desk);
   /*---(direct id)----------------------*/
   x_ndesk = yX11_desk_count ();
   DEBUG_DESK   yLOG_value   ("x_ndesk"   , x_ndesk);
   --rce;  if  (a_desk >=  0  && a_desk < x_ndesk      ) {
      DEBUG_DESK   yLOG_exit   (__FUNCTION__);
      return a_desk;
   }
   else if     (a_desk >= '0' && a_desk < x_ndesk + '0') {
      DEBUG_DESK   yLOG_exit    (__FUNCTION__);
      return a_desk - '0';
   }
   /*---(cursoring)----------------------*/
   else {
      DEBUG_DESK   yLOG_char    ("a_desk"    , a_desk);
      yX11_desk_whoami  (&o, NULL, NULL, NULL, NULL, NULL);
      switch (a_desk) {
      case '[' : a_desk = 0;                    break;
      case '<' : a_desk = o - 1;                break;
      case '.' : a_desk = o;                    break;
      case '>' : a_desk = o + 1;                break;
      case ']' : a_desk = x_ndesk - 1;          break;
      case -1  :
                 DEBUG_DESK   yLOG_exit    (__FUNCTION__);
                 return a_desk;
                 break;
      default  :
                 DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
                 return rce;

      }
   }
   /*---(limits)-------------------------*/
   if      (a_desk < 0)         a_desk = 0;
   else if (a_desk >= x_ndesk)  a_desk = x_ndesk - 1;
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return a_desk;
}

char
yx11_yvikeys__winplay   (char a_type, uchar a_abbr, char d, short x, short y, short w, short t)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid       =   -1;
   char        nd          =    0;
   /*---(header)-------------------------*/
   DEBUG_DESK   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DESK   yLOG_char    ("a_abbr"    , a_abbr);
   rc = yx11_yvikeys_valid (a_abbr);
   DEBUG_DESK   yLOG_value   ("valid"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(exists)-------------------------*/
   x_winid = yx11_yvikeys_exists (a_abbr);
   DEBUG_DESK   yLOG_value   ("exists"    , x_winid);
   --rce;  if (x_winid < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(desktop)------------------------*/
   switch (a_type) {
   case 'b' :  yX11_desk_whoami  (&nd, NULL, NULL, NULL, NULL, NULL);  break;
   case 'g' :  yX11_win_where (x_winid, &nd, NULL, NULL, NULL, NULL);  break;
   default  :  nd = yx11_yvikeys__desktop (d);                         break;
   }
   DEBUG_DESK   yLOG_value   ("nd"        , nd);
   --rce;  if (nd < -1) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(modify)-------------------------*/
   rc = yX11_win_exact (x_winid, nd, x, y, w, t);
   DEBUG_DESK   yLOG_value   ("winexact"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(desktop)------------------------*/
   switch (a_type) {
   case 't' : case 'g' :
      if (nd != -1)  yX11_desk_goto (nd + '0');
      break; 
   }
   /*---(activate)-----------------------*/
   switch (a_type) {
   case 'b' : case 't' : case 'g' :
      yx11_win__activate (x_winid, nd);
      break;
   }
   /*---(complete)-----------------------*/
   DEBUG_DESK   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yX11_yvikeys_winexact   (uchar a_abbr, char d, short x, short y, short w, short t)
{
   return yx11_yvikeys__winplay ('e', a_abbr, d, x, y, w, t);
}

char
yX11_yvikeys_winplace   (char *a_string)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       x, y, w, t;
   /*---(get size)-----------------------*/
   rc = yx11_loc_sizing (a_string [4], a_string [6], &x, &y, &w, &t);
   --rce;  if (rc < 0) {
      DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   return yx11_yvikeys__winplay ('e', a_string [0], a_string [2], x, y, w, t);
}

char
yX11_yvikeys_winbring   (uchar a_abbr)
{
   return yx11_yvikeys__winplay ('b', a_abbr, '.', -1, -1, -1, -1);
}

char
yX11_yvikeys_wingoto    (uchar a_abbr)
{
   return yx11_yvikeys__winplay ('g', a_abbr, -1, -1, -1, -1, -1);
}

char
yX11_yvikeys_winsend    (uchar a_abbr, char d)
{
   return yx11_yvikeys__winplay ('s', a_abbr, d, -1, -1, -1, -1);
}

char
yX11_yvikeys_wintake    (uchar a_abbr, char d)
{
   return yx11_yvikeys__winplay ('t', a_abbr, d, -1, -1, -1, -1);
}

char
yX11_yvikeys_mydesk     (char d)
{
   char        rc          =    0;
   long        x_winid       =   -1;
   char        x_desk      =    0;
   rc = yX11_win_whoami (&x_winid, NULL, NULL, NULL, NULL, NULL);
   yX11_desk_goto     (d);
   yx11_loc_exact     (x_winid, d, -1, -1, -1, -1);
   yx11_win__activate (x_winid, d);
   return rc;
}

char
yX11_yvikeys_myhome     (short x, short y)
{
   char        rc          =    0;
   long        x_winid       =   -1;
   short       nx          =    0;
   short       ny          =    0;
   char        x_tries     =    0;
   yX11_win_whoami (&x_winid, NULL, NULL, NULL, NULL, NULL);
   while (x != nx || y != ny)  {
      rc = yX11_win_exact (x_winid, -1, x, y, -1, -1);
      usleep (100000);  /* appears to have a update/caching delay */
      yx11_desk_inventory ('y');
      rc = yX11_win_where (x_winid, NULL, &nx, &ny, NULL, NULL);
      if (++x_tries > 3)  break;
   }
   return rc;
}

char
yX11_yvikeys_mysize     (short w, short t)
{
   char        rc          =    0;
   long        x_winid       =   -1;
   short       nw          =    0;
   short       nt          =    0;
   char        x_tries     =    0;
   yX11_win_whoami (&x_winid, NULL, NULL, NULL, NULL, NULL);
   while (w != nw || t != nt)  {
      rc = yX11_win_exact (x_winid, -1, -1, -1, w, t);
      usleep (100000);  /* appears to have a update/caching delay */
      yx11_desk_inventory ('y');
      rc = yX11_win_where (x_winid, NULL, NULL, NULL, &nw, &nt);
      if (++x_tries > 3)  break;
   }
   return rc;
}

char
yX11_yvikeys_mysizer    (short w, short t, short m, short s)
{
   char        rc          =    0;
   long        x_winid       =   -1;
   short       ow          =    0;
   short       ot          =    0;
   short         i           =    0;
   short         nw          =    0;
   short         nt          =    0;
   yX11_win_whoami (&x_winid, NULL, NULL, NULL, &ow, &ot);
   for (i = 1; i <= s; ++i) {
      nw = w + (w - ow) / s;
      nt = t + (t - ot) / s;
      rc = yX11_yvikeys_mysize (nw, nt);
      usleep (1000 * m);
   }
   return rc;
}



/*====================------------------------------------====================*/
/*===----                    unit testing accessor                     ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;}

char*            /* [------] unit test accessor ------------------------------*/
yX11__unit_yvikeys      (char *a_question, int a_num)
{
   /*---(locals)-----------+-----+-----+-*/
   char        s           [LEN_LABEL];
   char        t           [LEN_RECD ];
   int         i           =    0;
   /*---(initialize)---------------------*/
   ystrlcpy (unit_answer, "YVIKEYS unit     : unknown request", LEN_RECD);
   yx11_full_refresh ('y');
   /*---(string testing)-----------------*/
   if      (strncmp (a_question, "count"   , 20)  == 0) {
      snprintf (unit_answer, LEN_RECD, "YVIKEYS count    : %d", s_nshort);
   }
   else if (strncmp (a_question, "entry"   , 20)  == 0) {
      if (a_num >= 0 && a_num < s_nshort)
         snprintf (unit_answer, LEN_RECD, "YVIKEYS ent (%2d) : %c  %d", a_num, s_shorts [a_num].abbr, s_shorts [a_num].id);
      else
         snprintf (unit_answer, LEN_RECD, "YVIKEYS ent (%2d) : -  -", a_num);
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}
