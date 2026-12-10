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
   /*> /+---(locals)-----------+-----+-----+-+/                                                                 <* 
    *> char        rce         =  -10;                                                                          <* 
    *> char        rc          =    0;                                                                          <* 
    *> char        x_pre       [LEN_HUND]  = "";                                                                <* 
    *> char        x_loc       [LEN_HUND]  = "";                                                                <* 
    *> char        x_suf       [LEN_HUND]  = "";                                                                <* 
    *> char        x_cmd       [LEN_RECD]  = "";                                                                <* 
    *> short       x, y, w, t;                                                                                  <* 
    *> int         c           =    0;                                                                          <* 
    *> int         x_tries     =    0;                                                                          <* 
    *> long        x_id        =    0;                                                                          <* 
    *> int         x_len       =    0;                                                                          <* 
    *> int         i           =    0;                                                                          <* 
    *> int         n           =   -1;                                                                          <* 
    *> char        nd          =    0;                                                                          <* 
    *> /+---(header)-------------------------+/                                                                 <* 
    *> DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                                                <* 
    *> /+---(defense)------------------------+/                                                                 <* 
    *> /+> rc = yx11_base_defense ();                                                     <*                    <* 
    *>  *> DEBUG_DESK   yLOG_value   ("defense"   , rc);                                  <*                    <* 
    *>  *> --rce;  if (rc < 0) {                                                          <*                    <* 
    *>  *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                              <*                    <* 
    *>  *>    return rce;                                                                 <*                    <* 
    *>  *> }                                                                              <+/                   <* 
    *> /+---(defense)------------------------+/                                                                 <* 
    *> nd = yx11_yvikeys__desktop   (a_desk);                                                                   <* 
    *> DEBUG_DESK   yLOG_value   ("nd"        , nd);                                                            <* 
    *> --rce;  if (nd < -1) {                                                                                   <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                        <* 
    *>    return rce;                                                                                           <* 
    *> }                                                                                                        <* 
    *> /+---(defense)------------------------+/                                                                 <* 
    *> x_len = strlen (a_color);                                                                                <* 
    *> --rce;  if (x_len == 0) {                                                                                <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                        <* 
    *>    return rce;                                                                                           <* 
    *> }                                                                                                        <* 
    *> DEBUG_DESK   yLOG_info    ("a_color"   , a_color);                                                       <* 
    *> for (i = 0; i < MAX_TINTS; ++i) {                                                                        <* 
    *>    if (s_tints [i].abbr == 0)                                      break;                                <* 
    *>    if (x_len == 1)  if (s_tints [i].abbr != a_color [0])           continue;                             <* 
    *>    if (x_len >  1)  if (strcmp (s_tints [i].terse, a_color) != 0)  continue;                             <* 
    *>    n = i;                                                                                                <* 
    *>    break;                                                                                                <* 
    *> }                                                                                                        <* 
    *> DEBUG_DESK   yLOG_value   ("n"         , n);                                                             <* 
    *> --rce;  if (n < 0) {                                                                                     <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                        <* 
    *>    return rce;                                                                                           <* 
    *> }                                                                                                        <* 
    *> DEBUG_DESK   yLOG_complex ("color"     , "%2d, %-20.20s, %s", n, s_tints [n].terse, s_tints [n].tint);   <* 
    *> /+---(location)-----------------------+/                                                                 <* 
    *> rc = yx11_loc_sizing (a_abbr, a_scrn, &x, &y, &w, &t);                                                   <* 
    *> DEBUG_DESK   yLOG_value   ("location"  , rc);                                                            <* 
    *> --rce;  if (rc < 0) {                                                                                    <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                        <* 
    *>    return rce;                                                                                           <* 
    *> }                                                                                                        <* 
    *> DEBUG_DESK   yLOG_complex ("place"     , "%4dx, %4dy, %4dw, %4dt", x, y, w, t);                          <* 
    *> /+---(inventory)----------------------+/                                                                 <* 
    *> yx11_full_refresh ('y');                                                                                 <* 
    *> c = S_nwin;                                                                                              <* 
    *> /+---(command)------------------------+/                                                                 <* 
    *> sprintf (x_pre, "Eterm --tint %-20.20s --trans", s_tints [n].tint);                                      <* 
    *> /+> sprintf (x_loc, "--desktop %d --geometry %dx%d+%d+%d", nd, w / 6 - 2, t / 10 - 2, x, y);   <+/       <* 
    *> sprintf (x_loc, "--desktop %d --geometry %dx1+0+0", nd, s_tints [n].abbr);                               <* 
    *> sprintf (x_suf, "--buttonbar 0 --scrollbar 0 > /dev/null 2> /dev/null &");                               <* 
    *> sprintf (x_cmd, "%s %s %s", x_pre, x_loc, x_suf);                                                        <* 
    *> DEBUG_DESK   yLOG_info    ("command"   , x_cmd);                                                         <* 
    *> rc = system  (x_cmd);                                                                                    <* 
    *> DEBUG_DESK   yLOG_value   ("system"    , rc);                                                            <* 
    *> /+---(sleep)--------------------------+/                                                                 <* 
    *> while (c == S_nwin && x_tries < 10) {                                                                    <* 
    *>    usleep (100000);  /+ appears to have a update/caching delay +/                                        <* 
    *>    yx11_full_refresh ('y');                                                                              <* 
    *>    ++x_tries;                                                                                            <* 
    *> }                                                                                                        <* 
    *> --rce;  if (c == S_nwin) {                                                                               <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                        <* 
    *>    return rce;                                                                                           <* 
    *> }                                                                                                        <* 
    *> x_id = S_wins [S_nwin - 1].wi_winid;                                                                     <* 
    *> DEBUG_DESK   yLOG_value   ("x_id"      , x_id);                                                          <* 
    *> /+---(place)--------------------------+/                                                                 <* 
    *> yX11_win_exact (x_id, nd, x, y, w, t);                                                                   <* 
    *> /+---(complete)-----------------------+/                                                                 <* 
    *> DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                                <* 
    *> return x_id;                                                                                             <*/
}

char
yx11_win__ratios        (int a_c1, int a_c2, int a_c3, float *r_r1, float *r_r2)
{
   /*> /+---(lcoals)-----------+-----+-----+-+/                                                <* 
    *> float       r1, r2;                                                                     <* 
    *> /+---(header)-------------------------+/                                                <* 
    *> DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                               <* 
    *> DEBUG_DESK   yLOG_complex ("terse"     , "%8d c1, %8d c2, %8d c3", a_c1, a_c2, a_c3);   <* 
    *> if (a_c1 == 0)  a_c1 = 1;                                                               <* 
    *> if (a_c2 < 10)  r1 = 0;                                                                 <* 
    *> else            r1 = ((float) a_c2 / (float) a_c1);                                     <* 
    *> if (a_c3 < 10)  r2 = 0;                                                                 <* 
    *> else            r2 = ((float) a_c3 / (float) a_c1);                                     <* 
    *> DEBUG_DESK   yLOG_complex ("ratio"     , "%4.2fr1, %4.2fr2", r1, r2);                   <* 
    *> if (r_r1 != NULL)  *r_r1 = r1;                                                          <* 
    *> if (r_r2 != NULL)  *r_r2 = r2;                                                          <* 
    *> DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                               <* 
    *> return 0;                                                                               <*/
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
   /*> float       x_r1, x_r2;                                                                          <* 
    *> char        x_hex       [LEN_TERSE] = "";                                                        <* 
    *> char        x_base      [LEN_LABEL] = "";                                                        <* 
    *> int         i           =    0;                                                                  <* 
    *> /+---(header)-------------------------+/                                                         <* 
    *> DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                                        <* 
    *> /+---(prepare)------------------------+/                                                         <* 
    *> if (r_hex != NULL)  strcpy (r_hex, "");                                                          <* 
    *> sprintf (x_hex, "õ%02x%02x%02x", a_red, a_grn, a_blu);                                           <* 
    *> DEBUG_DESK   yLOG_info    ("x_hex"     , x_hex);                                                 <* 
    *> /+---(specific)-----------------------+/                                                         <* 
    *> for (i = 0; i < MAX_COLORS; ++i) {                                                               <* 
    *>    if (strcmp (s_colors [i].terse, "---end---") == 0)  break;                                    <* 
    *>    if (strcmp (s_colors [i].color, x_hex)       != 0)  continue;                                 <* 
    *>    strcpy (x_base, s_colors [i].terse);                                                          <* 
    *>    break;                                                                                        <* 
    *> }                                                                                                <* 
    *> /+> if      (strcmp (x_hex, "õ553311") == 0)   strcpy (x_base, "brown");           <*            <* 
    *>  *> else if (strcmp (x_hex, "õcc8855") == 0)   strcpy (x_base, "BROWN");           <*            <* 
    *>  *> else if (strcmp (x_hex, "õ880000") == 0)   strcpy (x_base, "red");             <*            <* 
    *>  *> else if (strcmp (x_hex, "õff0000") == 0)   strcpy (x_base, "RED");             <*            <* 
    *>  *> else if (strcmp (x_hex, "õ007e00") == 0)   strcpy (x_base, "green");           <*            <* 
    *>  *> else if (strcmp (x_hex, "õ00cc00") == 0)   strcpy (x_base, "GREEN");           <*            <* 
    *>  *> else if (strcmp (x_hex, "õ555500") == 0)   strcpy (x_base, "yellow");          <*            <* 
    *>  *> else if (strcmp (x_hex, "õbbbb00") == 0)   strcpy (x_base, "YELLOW");          <*            <* 
    *>  *> else if (strcmp (x_hex, "õ117788") == 0)   strcpy (x_base, "blue");            <*            <* 
    *>  *> else if (strcmp (x_hex, "õ44bbdd") == 0)   strcpy (x_base, "BLUE");            <*            <* 
    *>  *> else if (strcmp (x_hex, "õ441588") == 0)   strcpy (x_base, "purple");          <*            <* 
    *>  *> else if (strcmp (x_hex, "õ9930ee") == 0)   strcpy (x_base, "PURPLE");          <*            <* 
    *>  *> else if (strcmp (x_hex, "õ773300") == 0)   strcpy (x_base, "gold");            <*            <* 
    *>  *> else if (strcmp (x_hex, "õee7700") == 0)   strcpy (x_base, "GOLD");            <*            <* 
    *>  *> else if (strcmp (x_hex, "õ771059") == 0)   strcpy (x_base, "crimson");         <*            <* 
    *>  *> else if (strcmp (x_hex, "õee2299") == 0)   strcpy (x_base, "CRIMSON");         <+/           <* 
    *> if (strcmp (x_base, "") != 0) {                                                                  <* 
    *>    DEBUG_DESK   yLOG_note    (x_base);                                                           <* 
    *>    if (r_hex != NULL)  sprintf (r_hex, "%s  %s", x_hex, x_base);                                 <* 
    *>    DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                     <* 
    *>    return 0;                                                                                     <* 
    *> }                                                                                                <* 
    *> /+---(all colors)---------------------+/                                                         <* 
    *> yx11_win__ratios (a_red, a_grn, a_blu, &x_r1, &x_r2);                                            <* 
    *> if      (a_red <  15 && a_grn <  15 && a_blu <  15)     strcpy (x_base, "k_bla·");               <* 
    *> else if (a_red > 225 && a_grn > 225 && a_blu > 225)     strcpy (x_base, "x_cle·");               <* 
    *> else if (x_r1 > 0.80 && x_r1 < 1.20 && x_r2 > 0.80 && x_r2 < 1.20)  strcpy (x_base, "s_ste·");   <* 
    *> /+---(primary red)--------------------+/                                                         <* 
    *> else if (a_red >= a_grn && a_red >= a_blu) {                                                     <* 
    *>    DEBUG_DESK   yLOG_note    ("red is the highest");                                             <* 
    *>    yx11_win__ratios (a_red, a_grn, a_blu, &x_r1, &x_r2);                                         <* 
    *>    if (x_r1 <  0.20) {                                                                           <* 
    *>       if      (x_r2 <   0.20)            strcpy (x_base, "r_red·");                              <* 
    *>       else if (x_r2 <=  0.70)            strcpy (x_base, "m_mag·");                              <* 
    *>       else                               strcpy (x_base, "e_egg·");                              <* 
    *>    }                                                                                             <* 
    *>    else if (x_r2 < 0.20) {                                                                       <* 
    *>       if      (x_r1 <   0.40)            strcpy (x_base, "o_ora·");                              <* 
    *>       else if (x_r1 <=  0.70)            strcpy (x_base, "d_gol·");                              <* 
    *>       else                               strcpy (x_base, "y_yel·");                              <* 
    *>    }                                                                                             <* 
    *>    else {                                                                                        <* 
    *>       if (x_r1 >= x_r2)                  strcpy (x_base, "w_bro·");                              <* 
    *>       else {                                                                                     <* 
    *>          if (x_r2 >= 0.80)               strcpy (x_base, "v_vel·");                              <* 
    *>          else                            strcpy (x_base, "c_cri·");                              <* 
    *>       }                                                                                          <* 
    *>    }                                                                                             <* 
    *> }                                                                                                <* 
    *> /+---(primary green)------------------+/                                                         <* 
    *> /+                                                                                               <* 
    *>  *> a   a_app·   apple                 õ559900    5609728                             <*         <* 
    *>  *> g   g_grn·   green                 õ009900      39168                             <*         <* 
    *>  *> f   f_for·   forest                õ007733      30515                             <*         <* 
    *>  *> t   t_tur·   turquoise             õ006666      26214                             <*         <* 
    *>  +/                                                                                              <* 
    *> else if (a_grn > a_red && a_grn >= a_blu) {                                                      <* 
    *>    DEBUG_DESK   yLOG_note    ("green is the highest");                                           <* 
    *>    yx11_win__ratios (a_grn, a_red, a_blu, &x_r1, &x_r2);                                         <* 
    *>    if (x_r1 <  0.20) {                                                                           <* 
    *>       if      (x_r2 <   0.20)            strcpy (x_base, "g_gre·");                              <* 
    *>       else if (x_r2 <=  0.70)            strcpy (x_base, "f_for·");                              <* 
    *>       else                               strcpy (x_base, "t_tur·");                              <* 
    *>    }                                                                                             <* 
    *>    else if (x_r2 < 0.20) {                                                                       <* 
    *>       strcpy (x_base, "a_app·");                                                                 <* 
    *>    }                                                                                             <* 
    *> }                                                                                                <* 
    *> /+---(primary blue)-------------------+/                                                         <* 
    *> /+                                                                                               <* 
    *>  *> n   n_cya·   cyan                  õ004499      17561                             <*         <* 
    *>  *> b   b_blu·   blue                  õ0000dd        221                             <*         <* 
    *>  *> p   p_pur·   purple                õ490099    4784281                             <*         <* 
    *>  +/                                                                                              <* 
    *> else if (a_blu > a_red && a_blu > a_grn) {                                                       <* 
    *>    DEBUG_DESK   yLOG_note    ("blue is the highest");                                            <* 
    *>    yx11_win__ratios (a_blu, a_red, a_grn, &x_r1, &x_r2);                                         <* 
    *>    if (x_r1 <  0.20) {                                                                           <* 
    *>       if      (x_r2 <   0.20)            strcpy (x_base, "b_blu·");                              <* 
    *>       else                               strcpy (x_base, "n_cya·");                              <* 
    *>    }                                                                                             <* 
    *>    else if (x_r2 < 0.20) {                                                                       <* 
    *>       strcpy (x_base, "p_pur·");                                                                 <* 
    *>    }                                                                                             <* 
    *> }                                                                                                <* 
    *> /+---(save-back)----------------------+/                                                         <* 
    *> DEBUG_DESK   yLOG_note    (x_base);                                                              <* 
    *> if (r_hex != NULL)  sprintf (r_hex, "%s  %s", x_hex, x_base);                                    <* 
    *> /+---(complete)-----------------------+/                                                         <* 
    *> DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                        <* 
    *> return 0;                                                                                        <*/
}

char
yX11_win__grabc         (long a_winid, short x_left, short x_topp, char a_type, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   /*> char        rce         =  -10;                                                                                                <* 
    *> char        x_tries     =    0;                                                                                                <* 
    *> XImage     *x_image     = NULL;                                                                                                <* 
    *> XColor      x_color;                                                                                                           <* 
    *> XWindowAttributes x_attr;                                                                                                      <* 
    *> int         x_status    =   -1;                                                                                                <* 
    *> int         r, g, b;                                                                                                           <* 
    *> char        x_hex       [LEN_LABEL] = "";                                                                                      <* 
    *> char        x_final     [LEN_LABEL] = "";                                                                                      <* 
    *> float       c           = 256.0 / 65536.0;                                                                                     <* 
    *> float       r1, r2;                                                                                                            <* 
    *> /+---(header)-------------------------+/                                                                                       <* 
    *> DEBUG_DESK   yLOG_enter   (__FUNCTION__);                                                                                      <* 
    *> DEBUG_DESK   yLOG_complex ("a_args"    , "%-10.10x, %x, %c, %4dx, %4dy", YX_DISP, a_winid, a_type, x, y);                      <* 
    *> /+---(default)------------------------+/                                                                                       <* 
    *> if (r_hex != NULL)  strcpy (r_hex, "");                                                                                        <* 
    *> if (r_red != NULL)  *r_red = 0;                                                                                                <* 
    *> if (r_grn != NULL)  *r_grn = 0;                                                                                                <* 
    *> if (r_blu != NULL)  *r_blu = 0;                                                                                                <* 
    *> /+---(adjust)-------------------------+/                                                                                       <* 
    *> if (a_type == 'c') {                                                                                                           <* 
    *>    x = 5 + (6  * x);                                                                                                           <* 
    *>    y = 5 + (10 * y);                                                                                                           <* 
    *>    DEBUG_DESK   yLOG_complex ("pos_fix"   , "%4dx, %4dy", x, y);                                                               <* 
    *> }                                                                                                                              <* 
    *> x += x_left;                                                                                                                   <* 
    *> y += x_topp;                                                                                                                   <* 
    *> /+---(window)-------------------------+/                                                                                       <* 
    *> if (a_winid <= 0) a_winid = XRootWindow (YX_DISP, XDefaultScreen(YX_DISP));                                                    <* 
    *> /+---(get pixel)----------------------+/                                                                                       <* 
    *> while (x_image == NULL && x_tries < 3) {                                                                                       <* 
    *>    x_image = XGetImage (YX_DISP, a_winid, x, y, 1, 1, AllPlanes, ZPixmap);                                                     <* 
    *>    DEBUG_DESK   yLOG_point   ("x_image"   , x_image);                                                                          <* 
    *>    ++x_tries;                                                                                                                  <* 
    *> }                                                                                                                              <* 
    *> --rce;  if (x_image == NULL) {                                                                                                 <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                                              <* 
    *>    return rce;                                                                                                                 <* 
    *> }                                                                                                                              <* 
    *> x_color.pixel = XGetPixel (x_image, 0, 0);                                                                                     <* 
    *> XDestroyImage (x_image);                                                                                                       <* 
    *> x_status = XGetWindowAttributes (YX_DISP, a_winid, &x_attr);                                                                   <* 
    *> --rce;  if (x_status == False) {                                                                                               <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                                              <* 
    *>    return rce;                                                                                                                 <* 
    *> }                                                                                                                              <* 
    *> --rce;  if (x_attr.map_state != IsViewable) {                                                                                  <* 
    *>    DEBUG_DESK   yLOG_exitr   (__FUNCTION__, rce);                                                                              <* 
    *>    return rce;                                                                                                                 <* 
    *> }                                                                                                                              <* 
    *> XQueryColor (YX_DISP, x_attr.colormap, &x_color);                                                                              <* 
    *> /+> sprintf (x_hex, "õ%04x%04x%04x", x_color, x_color.red, x_color.green, x_color.blue);   <+/                                 <* 
    *> /+> DEBUG_DESK   yLOG_complex ("full"      , "%8dr, %8dg, %8db, %s", x_color.red, x_color.green, x_color.blue, x_hex);   <+/   <* 
    *> r = (x_color.red   >> 8);                                                                                                      <* 
    *> g = (x_color.green >> 8);                                                                                                      <* 
    *> b = (x_color.blue  >> 8);                                                                                                      <* 
    *> sprintf (x_hex, "õ%02x%02x%02x", r, g, b);                                                                                     <* 
    *> /+> DEBUG_DESK   yLOG_complex ("terse"     , "%8dr, %8dg, %8db, %s", r, g, b, x_hex);   <+/                                    <* 
    *> /+> r = x_color.red   * c;                                                         <*                                          <* 
    *>  *> g = x_color.green * c;                                                         <*                                          <* 
    *>  *> b = x_color.blue  * c;                                                         <*                                          <* 
    *>  *> sprintf (x_hex, "õ%02x%02x%02x", r, g, b);                                     <+/                                         <* 
    *> DEBUG_DESK   yLOG_complex ("terse"     , "%8dr, %8dg, %8db, %s", r, g, b, x_hex);                                              <* 
    *> /+---(DEBUGING)-----------------------+/                                                                                       <* 
    *> yx11_win__colors (r, g, b, x_final);                                                                                           <* 
    *> /+---(save-back)----------------------+/                                                                                       <* 
    *> if (r_hex != NULL)  ystrlcpy  (r_hex, x_final, LEN_TITLE);                                                                     <* 
    *> if (r_red != NULL)  *r_red = r;                                                                                                <* 
    *> if (r_grn != NULL)  *r_grn = g;                                                                                                <* 
    *> if (r_blu != NULL)  *r_blu = b;                                                                                                <* 
    *> /+---(complete)-----------------------+/                                                                                       <* 
    *> DEBUG_DESK   yLOG_exit    (__FUNCTION__);                                                                                      <* 
    *> return 0;                                                                                                                      <*/
}

char
yX11_win_grabc          (long a_winid, char a_type, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   return yX11_win__grabc (a_winid, 0, 0, a_type, x, y, r_hex, r_red, r_grn, r_blu);
}

char
yX11_root_grabc         (short x_left, short x_topp, short x, short y, char r_hex [LEN_TITLE], uchar *r_red, uchar *r_grn, uchar *r_blu)
{
   return yX11_win__grabc (0, x_left, x_topp, '-', x, y, r_hex, r_red, r_grn, r_blu);
}
