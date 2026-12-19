/*===[[ HEADER GUARD ]]=======================================================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YX11_guard
#define     YX11_guard              loaded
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


#include <ySTR_solo.h>
#include <X11/X.h>                   /* main header                           */
#include <X11/Xlib.h>                /* c-api (xlib) header                   */

/*---(moves)------------------------*/
#define  YX_NEXTWIN    'h'
#define  YX_PREVWIN    'd'
#define  YX_NEXTDESK   'k'
#define  YX_PREVDESK   'b'
#define  YX_NEXTWITH   'K'
#define  YX_PREVWITH   'B'
/*---(positions)--------------------*/

extern Display       *YX_DISP;
extern int            YX_SCRN;
extern Window         YX_BASE;
extern Window         YX_ROOT;
extern Window         YX_FOCU;
extern XEvent         YX_EVNT;
extern XKeyEvent      YX_SKEY;


#define    YX_FOCUSABLE   'y'
#define    YX_HIDDEN      'n'

#define    YX_SIZEABLE    'y'
#define    YX_FIXED       'n'

#define    YX_VERBOSE     'y'
#define    YX_SILENT      'n'


typedef    unsigned long   ulong;
typedef    unsigned int    uint;
typedef    unsigned char   uchar;
typedef    struct dirent   tDIRENT;



/*===[[ yX11_base.c ]]========================================================*/
/*········´ ´···········debugging·´ ´·········································*/
char       *yX11_version            (void);
/*········´ ´············start-up·´ ´·········································*/
char        yX11_start              (char*, int, int, char, char, char);
/*········´ ´············on-going·´ ´·········································*/
char        yX11_reset              (void);
char        yX11_screensize         (int *a_wide, int *a_tall, int *a_deep);
char        yX11_resize             (int a_wide, int a_tall);
char        yX11_move               (int a_xpos, int a_ypos);
/*········´ ´···········shut-down·´ ´·········································*/
char        yX11_end                (void);
ulong       yX11_focus              (void);
char        yX11_start_unit         (void);
char        yX11_cmdline            (void);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_desk.c ]]==================(··)==================================*/
char        yX11_desk_by_cursor     (char a_dir, char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_by_number     (char a_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_by_regex      (char a_regex [LEN_HUND], char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_verify        (char a_desk);
char        yX11_desk_whoami        (char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
/*········´ ´·············actions·´ ´···(··)··································*/
char        yX11_desk_cursor        (char a_dir);
char        yX11_desk_goto          (char a_desk);
char        yX11_desk_regex         (char a_regex [LEN_HUND]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_win.c ]]===================(··)==================================*/
/*········´ ´··············search·´ ´···(10)··································*/
short       yX11_win_count          (void);
short       yX11_win_by_cursor      (char a_dir, long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_winid       (long a_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_regex       (char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_focused        (long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_where          (long a_winid, char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_whoami         (long *r_winid, char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_verify         (long a_winid);
long        yX11_win_current        (char r_title [LEN_HUND], char *r_desk);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_term.c ]]==============(··)======================================*/
/*········´ ´·····················´ ´···(··)··································*/
long        yX11_term               (char a_desk, char a_abbr, char a_scrn, char a_tint);
char        yX11_win_get_color      (long a_winid, short x, short y, char r_hex [LEN_TERSE], uchar *r_red, uchar *r_grn, uchar *r_blu);
/*········´ ´················DONE·´ ´·········································*/



/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
char        yX11_window_names       (int a_max, int a_len, char *a_names []);

/*
 * rational limits...
 *   desktop names truncated at LEN_LABEL (20)
 *   window names truncated at  LEN_HUND  (100)
 *
 * all functions return index of current, and name in return a_name
 *
 *
 */

/*---(informational-only)-------------*/
char        yX11_desk_find          (char *a_regex, char *r_name, int *r_count);
char        yX11_desk_verify        (char a_desk);
/*---(updating)-----------------------*/
char        yX11_desk_goto          (char a_move);



/*===[[ yX11_desk.c ]]==================(··)==================================*/
/*········´ ´··············search·´ ´···(··)··································*/
char        yX11_desk_by_cursor     (char a_dir, char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_by_number     (char a_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_whoami        (char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_verify        (char a_desk);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_win.c ]]===============(··)======================================*/
/*········´ ´··············search·´ ´·········································*/
short       yX11_win_count          (void);
short       yX11_win_by_cursor      (char a_dir, long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_winid       (long a_winid , char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_regex       (char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_focused        (long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_where          (long a_winid , char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_whoami         (long *r_winid, char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_verify         (long a_winid);
/*········´ ´················DONE·´ ´·········································*/


/*---(act on current)-----------------*/
/*---(positioning)--------------------*/
char        yX11_win_place          (long a_winid, char a_desk, char a_abbr, char a_scrn);
char        yX11_win_exact          (long a_winid, char d, short x, short y, short w, short t);
char*       yX11_win_where_unit     (long a_win);

char        yX11_win_save           (void);
char        yX11_win_push           (short x, short y, short w, short t);
char        yX11_win_pop            (void);

char        yX11_win_bring          (long a_win);
char        yX11_win_goto           (long a_win);
char        yX11_win_send           (long a_winid, char a_desk);
char        yX11_win_take           (long a_winid, char a_desk);




char        yX11_yvikeys_term       (uchar *a_string);
char        yX11_yvikeys_sendkeys   (uchar *a_string);
char        yX11_yvikeys_blitzkeys  (uchar *a_string);

char        yX11_yvikeys_winexact   (uchar a_abbr, char d, short x, short y, short w, short t);
char        yX11_yvikeys_winplace   (char *a_string);
char        yX11_yvikeys_winbring   (uchar a_abbr);
char        yX11_yvikeys_wingoto    (uchar a_abbr);
char        yX11_yvikeys_winsend    (uchar a_abbr, char a_desk);
char        yX11_yvikeys_wintake    (uchar a_abbr, char a_desk);

char        yX11_yvikeys_mydesk     (char d);
char        yX11_yvikeys_myhome     (short x, short y);
char        yX11_yvikeys_mysize     (short w, short t);
char        yX11_yvikeys_mysizer    (short w, short t, short m, short s);

char        yX11_yvikeys_name       (uchar *a_string);

char        yX11_win_grabc          (long a_winid, char a_type, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu);
char        yX11_root_grabc         (short x_left, short x_topp, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu);


char        yX11_loc_categorize     (short a_left, short a_topp, short a_wide, short a_tall, char *r_locn, char *r_scrn, char *r_size);



#endif


