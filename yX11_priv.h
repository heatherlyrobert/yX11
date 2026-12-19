/*===[[ HEADER GUARD ]]=======================================================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YX11_priv_guard
#define     YX11_priv_guard         loaded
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



/*===[[ BEG_HEADER ]]=========================================================*/
/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-12345678901-12345678901-*/

/*===[[ ONE_LINERS ]]=========================================================*/

#define     P_FOCUS     "RS (run-time support)"
#define     P_NICHE     "xw (x-windows)"
#define     P_SUBJECT   "desktop and window control"
#define     P_PURPOSE   "provide consistent and simple X11/OpenGL setup/teardown"

#define     P_NAMESAKE  "melpomene-mousai (muse of drama)"
#define     P_HERITAGE  ""
#define     P_IMAGERY   ""
#define     P_REASON    ""

#define     P_ONELINE   P_NAMESAKE " " P_SUBJECT

#define     P_BASENAME  ""
#define     P_FULLPATH  ""
#define     P_SUFFIX    ""
#define     P_CONTENT   ""

#define     P_SYSTEM    "gnu/linux   (powerful, ubiquitous, technical, and hackable)"
#define     P_LANGUAGE  "ansi-c      (wicked, limitless, universal, and everlasting)"
#define     P_CODESIZE  "small       (less than 1,000 slocl)"
#define     P_DEPENDS   "xlib/glx"

#define     P_AUTHOR    "heatherlyrobert"
#define     P_CREATED   "2009-05"

#define     P_VERMAJOR  "1.--  working for everyday use, evolving but stable"
#define     P_VERMINOR  "1.1-  adding desktop control for zeus and scripting"
#define     P_VERNUM    "1.1v"
#define     P_VERTXT    "many small unit-test updates, not done yet"

#define     P_PRIORITY  "direct, simple, brief, vigorous, and lucid (h.w. fowler)"
#define     P_PRINCIPAL "[grow a set] and build your wings on the way down (r. bradbury)"
#define     P_REMINDER  "there are many better options, but i *own* every byte of this one"

/*===[[ END_HEADER ]]=========================================================*/

/*---[[ HEADER ]]-------------------------------------------------*

 *   niche         : xlib/opengl    (xwindows and opengl)
 *   application   : yX11           (standardize init and wrap-up)
 *   purpose       : provide consistent and simple X11/OpenGL setup/teardown
 *   base_system   : gnu/linux
 *   lang_name     : ansi-c         (because its right, just, and proper)
 *   created       : 2009-05        (near the start of my opengl training)
 *   author        : the_heatherlys
 *   dependencies  : xlib/glx
 *
 */
/*---[[ PURPOSE ]]------------------------------------------------*

 *   yXINIT is a set of library functions to provide highly reliable, testable,
 *   and consistent connection, setup, and destruction support for both XLIB for
 *   x-windows and GLX for opengl.  because every application has to accomplish
 *   these functions in a nearly consistent fashion, it is simple to ignore
 *   basic checks and safety precautions because it hasn't happened in a while.
 *   also, it is very easy to forget all the great things learned in this area
 *   as it is not a consistent focus.  the goal is to take a painful, tedious,
 *   onerous, haphazard, and error prone process and turn it a easy,
 *   flexible, predictable, rapid, and automated set of functions.
 *
 *   yXINIT will focus on...
 *      - establishing a connection with the x-server
 *      - gathering the key statistics that can be learned about that server
 *      - establishing a connection and visual for opengl
 *      - creating and mapping a window
 *      - getting default graphics contexts in place
 *      - destroying both the x-windows and opengl connections
 *      - putting a simple error handler in place
 *
 *   yXINIT will NOT provide...
 *      - event handling
 *      - any drawing
 *      - window handling outside of initial mapping
 *
 *   there are many existing libraries and utilities have been built by better
 *   programmers and are likely superior in speed, size, capability, and
 *   reliability; BUT, i would not have learned nearly as much using them,
 *   so i follow the adage..
 *
 *   TO TRULY LEARN> do not seek to follow in the footsteps of the men of old;
 *   seek what they sought ~ Matsuo Basho
 *
 *   the basic idea is to take the great ideas from existing frameworks
 *   without taking all the unneeded complexity that comes from backwards
 *   compatiblilty, odd viewpoints, and traditional understandings.
 *
 */
/*---[[ END HDOC ]]-----------------------------------------------------------*/



/*===[[ XLIB HEADERS ]]=======================================================*/
#include    <X11/Xutil.h>
#include    <X11/Xatom.h>               /* for setting up new protocol messages  */
#include    <X11/keysym.h>              /* for resolving keycodes/keysyms        */


/*===[[ STANDARD ]]===========================================================*/
#include    <stdio.h>        /* C_ANSI : strcpy, strlen, strchr, strcmp, ...  */
#include    <string.h>       /* C_ANSI : printf, snprintf, fgets, fopen, ...  */
#include    <stdlib.h>       /* C_ANSI : exit                                 */
#include    <memory.h>       /* C_ANSI : malloc                               */
#include    <sys/time.h>     /* C_UNIX : gettimeofday                         */
#include    <dirent.h>


/*===[[ GLX HEADERS ]]========================================================*/
#include <GL/gl.h>                   /* main header for opengl                */
#include <GL/glx.h>                  /* for xlib/opengl integration           */

/*===[[ CLIB HEADERS ]]=======================================================*/
#include    <yURG.h>         /* CUSTOM : heatherly urgent processing          */
#include    <yLOG.h>         /* CUSTOM : heatherly program logging            */
#include    <ySTR.h>         /* CUSTOM : heatherly string handling            */
#include    <yENV.h>         /* CUSTOM : heatherly environmental handling     */
#include    <yCONV.h>        /* CUSTOM : heatherly human-accessable formats   */
#include    <yREGEX.h>       /* CUSTOM : heatherly regular expressions        */
#include    <yEXEC.h>        /* CUSTOM : heatherly process execution          */
#include    <yDLST_solo.h>



/*===[[ WORKING FILES ]]======================================================*/
/*········´ ´··········production·´ ´·········································*/
#define     YX_DESKTOPS             "/tmp/yX11_desktops.txt"
#define     YX_WINDOWS              "/tmp/yX11_windows.txt"
#define     YX_KEYS                 "/tmp/yX11_keys.txt"
#define     YX_ACTIVE               "/tmp/yX11_active.txt"
/*········´ ´········unit-testing·´ ´·········································*/
#define     YX_UDESKTOPS            "/tmp/yX11_unit_desktops.txt"
#define     YX_UWINDOWS             "/tmp/yX11_unit_windows.txt"
#define     YX_UKEYS                "/tmp/yX11_unit_keys.txt"
#define     YX_UACTIVE              "/tmp/yX11_unit_active.txt"
/*········´ ´················DONE·´ ´·········································*/



/*===[[ TYPEDEFS ]]===========================================================*/
typedef    unsigned long ulong;
typedef    unsigned int  uint;
typedef    unsigned char uchar;

extern char   unit_answer [LEN_RECD];
extern char   G_print     [LEN_RECD];

/*> extern Display       *YX_DISP;                                                    <* 
 *> extern int            YX_SCRN;                                                    <* 
 *> extern Window         YX_BASE;                                                    <* 
 *> extern Window         YX_ROOT;                                                    <* 
 *> extern Window         YX_FOCU;                                                    <* 
 *> extern XEvent         YX_EVNT;                                                    <* 
 *> extern XKeyEvent      YX_SKEY;                                                    <*/

/*===[[ GLOBALS ]]============================================================*/
struct cXINIT   {
   char           name[300];
   /*---(from xlib_connect)------------*/
   /*> Display       *disp;                                                           <*/
   /*> int            scrn;                                                           <*/
   Screen        *scrn_ptr;
   Window         focu;
   char           focu_name[300];
   char           focusable;
   char           resizeable;
   /*---(from glx_connect)-------------*/
   XVisualInfo   *visu;
   /*---(from xlib_setup)--------------*/
   Colormap       cmap;
   /*> Window         base;                                                           <*/
   GC             con1;
   GC             con2;
   XWMHints       wmhints;
   /*---(from glx_setup)---------------*/
   GLXContext     gcon;
   /*---(from main loop)---------------*/
   XEvent         evnt;
   XKeyEvent      skey;
   int            x, y;
   uint           w, h;
   /*---(other)------------------------*/
   char           verbose;
};
typedef struct cXINIT tXINIT;
extern  tXINIT  gXINIT;



/*===[[ DATA MACROS ]]========================================================*/
#define    VERBOSE         gXINIT.verbose
#define    DEBUG_YXINIT    if (VERBOSE == 'y')

#define    SCRN_PTR   gXINIT.scrn_ptr
#define    FOCU_NAME  gXINIT.focu_name
#define    CAN_FOCUS  gXINIT.focusable
#define    CAN_SIZE   gXINIT.resizeable
#define    VISU       gXINIT.visu
#define    CMAP       gXINIT.cmap
#define    GCON       gXINIT.gcon
#define    HINTS      gXINIT.wmhints

#define    TITLE      gXINIT.name
#define    X          gXINIT.x
#define    Y          gXINIT.y
#define    WIDTH      gXINIT.w
#define    HEIGHT     gXINIT.h





/*===[[ yX11_base.c ]]==================(··)==================================*/
/*········´ ´·············program·´ ´···(·2)··································*/
char        yX11_reset              (void);



/*===[[ yX11_desk.c ]]==================(··)==================================*/
/*········´ ´·············program·´ ´···(·2)··································*/
char        yx11_desk_purge         (void);
char        yx11_desk_init          (void);
/*········´ ´···········inventory·´ ´···(··)··································*/
char        yx11_desk__parse        (char a_recd [LEN_RECD]);
char        yx11_desk_inventory     (char a_real);
/*········´ ´··············search·´ ´···(··)··································*/
char        yx11_desk__search       (char a_type, char a_dir, char a_desk, char a_regex [LEN_HUND], char *r_desk, char r_label [LEN_LABEL], char *r_curr, short *r_wide, short *r_tall, char *r_nwin, char *r_count, char d_entry [LEN_HUND]);
char        yX11_desk_by_cursor     (char a_dir, char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_by_number     (char a_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_by_regex      (char a_regex [LEN_HUND], char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
char        yX11_desk_verify        (char a_desk);
char        yX11_desk_whoami        (char *r_desk, char r_label [LEN_LABEL], short *r_wide, short *r_tall, char *r_nwin, char d_entry [LEN_HUND]);
/*········´ ´·············actions·´ ´···(··)··································*/
char        yx11_desk__change       (char a_desk);
char        yX11_desk_cursor        (char a_dir);
char        yX11_desk_goto          (char a_desk);
char        yX11_desk_regex         (char a_regex [LEN_HUND]);
/*········´ ´···········debugging·´ ´···(··)··································*/
char*       yx11_desk__entry        (char a_type, char n);
char*       yx11_desk_titles        (void);
char*       yx11_desk_empty         (void);
char*       yx11_desk_entry         (char n);
char*       yx11_desk_by_cur_unit   (char a_dir);
char*       yx11_desk_by_num_unit   (char a_desk);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_win.c ]]===============(27)======================================*/
/*········´ ´·············program·´ ´···(·3)··································*/
char        yx11_win__wipe          (int n);
char        yx11_win_purge          (void);
char        yx11_win_init           (void);
/*········´ ´···········inventory·´ ´···(·5)··································*/
char        yx11_win__type          (char a_title [LEN_HUND]);
char        yx11_win__parse         (char a_recd [LEN_RECD]);
char        yx11_win_inventory      (char a_real);
char        yx11_win__parse_active  (char a_recd [LEN_RECD]);
char        yx11_win_get_active     (char a_real);
/*········´ ´··············search·´ ´···(10)··································*/
short       yX11_win_count          (void);
short       yx11_win__search        (char a_type, char a_dir, long a_winid, char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, short *r_count, char d_entry [LEN_HALF]);
short       yX11_win_by_cursor      (char a_dir, long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_winid       (long a_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_by_regex       (char a_regex [LEN_HUND], long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_focused        (long *r_winid, char r_hex [LEN_TERSE], char r_title [LEN_HUND], char *r_focus, char *r_type, char *r_desk, short *r_left, short *r_topp, char *r_scrn, char *r_locn, short *r_wide, short *r_tall, char *r_size, char d_entry [LEN_HALF]);
short       yX11_win_where          (long a_winid, char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_whoami         (long *r_winid, char *r_desk, short *r_left, short *r_topp, short *r_wide, short *r_tall); 
short       yX11_win_verify         (long a_winid);
long        yX11_win_current        (char r_title [LEN_HUND], char *r_desk);
/*········´ ´············counters·´ ´···(·3)··································*/
char        yx11_desk_clear_wins    (void);
char        yx11_desk_add_win       (char a_desk);
char        yx11_desk_sub_win       (char a_desk);
/*········´ ´···········debugging·´ ´···(·6)··································*/
char*       yx11_win__entry         (char a_type, short n);
char*       yx11_win_titles         (void);
char*       yx11_win_empty          (void);
char*       yx11_win_entry          (int n);
char*       yx11_win_by_cur_unit    (char a_dir);
char*       yx11_win_by_win_unit    (long a_winid);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_term.c ]]==============(··)======================================*/
/*········´ ´·····················´ ´···(··)··································*/
char        yx11_term_tint          (char a_abbr, char a_name [LEN_TERSE], char *r_abbr, char r_name [LEN_TERSE], char r_tint [LEN_TERSE]);
long        yX11_term               (char a_desk, char a_abbr, char a_scrn, char a_tint);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yX11_keys.c ]]==============(··)======================================*/
/*········´ ´·····················´ ´···(··)··································*/
/*········´ ´·············details·´ ´·········································*/
Time        yx11_keys__timestamp    (void);
char        yx11_keys__sendheld     (char a_mods [LEN_TERSE], char a_dir);
char        yx11_keys__sendone      (long a_winid, char a_mods [LEN_TERSE], u_long a_keysym);
char        yx11_keys__reset        (void);
/*········´ ´···············major·´ ´·········································*/
char        yx11_keys__control      (uchar a_ch);
char        yx11_keys__normal       (uchar a_ch);
char        yx11_keys__slashed      (uchar a_ch);
char        yx11_keys__more         (uchar a_ch);
/*········´ ´··············public·´ ´·········································*/
char        yX11_keys_send          (long a_winid, uchar a_keys [LEN_RECD]);
char        yX11_keys_send_current  (uchar *a_keys);
char        yX11_keys_blitz         (long a_winid, uchar a_keys [LEN_RECD]);
/*········´ ´················DONE·´ ´·········································*/





/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
char        yx11_base_defense       (void);
char        yX11_base__connect      (void);
char        yX11_base__create       (void);
char        yX11_base__destroy      (void);

char        yX11_opengl__connect    (void);
char        yX11_opengl__create     (void);
char        yX11_opengl__destroy    (void);

int         yX11__error             (Display *a_disp, XErrorEvent *a_event);


/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/

/*---(counters)-------------*/
/*---(program)--------------*/
/*---(inventory)------------*/
char        yx11_full_refresh       (char a_real);
/*> char*       yX11__unit_desk         (char *a_question, int a_num);                <*/



/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
/*---(inventory)------------*/
char        yx11_win__activate      (long a_winid, char a_desk);
char*       yX11__unit_win          (char *a_question, long a_num);


char        yx11_keys__control      (uchar a_ch);
char        yx11_keys__normal       (uchar a_ch);
char        yx11_keys__extended     (uchar a_ch);
char        yx11_keys__extra        (uchar a_ch);
char*       yX11__unit_keys         (char *a_question, int a_num);
char        yx11__unit_keys_read    (void);


char        yx11_loc_by_size        (short a_wide, short a_tall, char *r_desc);
char        yx11_loc_by_locn        (char a_size, short a_left, short a_topp, char *r_desc, char *r_scrn);
char        yx11_loc_init           (void);
char        yx11_loc_sizing         (char a_abbr, char a_scrn, short *a_left, short *a_topp, short *a_wide, short *a_tall);
char*       yX11__unit_loc          (char *a_question, int a_num, char a_scrn);

char        yx11_yvikeys_purge      (void);
char        yx11_yvikeys_valid      (uchar a_abbr);
char        yx11_yvikeys__desktop   (char a_desk);
char*       yX11__unit_yvikeys      (char *a_question, int a_num);



char        yx11_proc_gather        (void);
#endif

