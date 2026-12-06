#include <os_extension.h>
#include <ultra64.h>
#include "juego/juego.h"
#include "juego/constantes.h"
#include "entrada/mandos_juego.h"
#include "audio/musica.h"
#include "audio/efectos_sonido.h"
#include "jugador/inventario.h"
#include "jugador/vista_bond.h"
#include "menus/trucos.h"
#include "personajes/personajes.h"
#include "depuracion/manejador_menu_depuracion.h"
#include "guardado/carpetas_partida.h"
#include "menus/menus.h"
#include "armas/armas.h"
#include "interfaz/idioma.h"
#include "objetos/manejador_objetos.h"
#include "jugador/jugadores.h"
#include "recursos/textos/LmiscE.h"
#include "graficos/modelos.h"

//#include "chraicommands.h" /* needed for ai list commands, remove when moving global ai lists to chraicommands/chrai */
// bss


u8 g_CheatPlayerTextRelated[CHEAT_INVALID + 1];

#pragma region ButtonCodes

//D:8003F430
u16 mBtnCheatExtraMPChars[] = {
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          D_JPAD
};

//D:8003F444
u16 mBtnCheatInvincibility[] = {
    L_TRIG |          D_JPAD,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          R_JPAD,
    L_TRIG |          D_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          R_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS
};

//D:8003F458
u16 mBtnCheatAllGuns[] = {
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          D_JPAD,
    L_TRIG |          D_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
             R_TRIG | U_JPAD,
    L_TRIG |          L_CBUTTONS

};
//D:8003F46C
u16 mBtnCheatMaxAmmo[] = {
    L_TRIG | R_TRIG | R_CBUTTONS  ,
             R_TRIG | U_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG | R_TRIG | L_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
             R_TRIG | L_JPAD

};
//D:8003F480
u16 mBtnCheatInvalid[] = {
    L_TRIG |          U_JPAD,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | D_CBUTTONS ,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | R_CBUTTONS ,
    L_TRIG | R_TRIG | D_JPAD

};
//D:8003F494
u16 mBtnCheatDeactivateInvincibilityMulti[] = {
             R_TRIG | R_JPAD,
    L_TRIG |          L_JPAD,
    L_TRIG |          L_JPAD,
             R_TRIG | U_JPAD,
    L_TRIG |          D_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          D_JPAD,
    L_TRIG |          U_CBUTTONS
};
//D:8003F4A8
u16 mBtnCheatLineMode[] = {
             R_TRIG | D_CBUTTONS ,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | U_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
             R_TRIG | U_JPAD,
    L_TRIG |          D_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | L_CBUTTONS ,
             R_TRIG | U_CBUTTONS

};
//D:8003F4BC
u16 mBtnCheatInvisibility[] = {
             R_TRIG | L_CBUTTONS ,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
             R_TRIG | U_JPAD,
    L_TRIG |          L_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
             R_TRIG | R_JPAD
};
//D:8003F4D0
u16 mBtnCheatBondPhase[] = {
    L_TRIG |          U_CBUTTONS ,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
             R_TRIG | U_JPAD,
    L_TRIG |          R_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG |          U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS
};
//D:8003F4E4
u16 mBtnCheatDam[] = {
    L_TRIG | R_TRIG | U_CBUTTONS  ,
             R_TRIG | L_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          D_CBUTTONS ,
             R_TRIG | U_JPAD,
    L_TRIG |          D_JPAD,
             R_TRIG | R_CBUTTONS ,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
             R_TRIG | D_CBUTTONS
};
//D:8003F4F8
u16 mBtnCheatFacility[] = {
    L_TRIG | R_TRIG | U_CBUTTONS  ,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          L_JPAD,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          L_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          R_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          R_JPAD
};
//D:8003F50C
u16 mBtnCheatRunway[] = {
    L_TRIG | R_TRIG | L_JPAD,
             R_TRIG | L_JPAD,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG |          L_JPAD,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG |          D_JPAD,
             R_TRIG | L_CBUTTONS
};
//D:8003F520
u16 mBtnCheatSurface[] = {
             R_TRIG | L_CBUTTONS ,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          L_JPAD,
             R_TRIG | U_JPAD,
             R_TRIG | L_JPAD,
    L_TRIG |          U_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          R_JPAD,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG | R_TRIG | D_JPAD,
};
//D:8003F534
u16 mBtnCheatBunker[] = {
    L_TRIG |          D_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG |          R_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG | R_TRIG | U_JPAD,
             R_TRIG | R_CBUTTONS ,
    L_TRIG |          U_JPAD,
};
//D:8003F548
u16 mBtnCheatSilo[] = {
    L_TRIG |          U_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          L_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          U_CBUTTONS ,
             R_TRIG | R_JPAD,
             R_TRIG | R_JPAD,
             R_TRIG | R_CBUTTONS
};
//D:8003F55C
u16 mBtnCheatFrigate[] = {
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          D_JPAD,
             R_TRIG | R_CBUTTONS ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
             R_TRIG | U_JPAD
};
//D:8003F570
u16 mBtnCheatSurface2[] = {
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG |          R_CBUTTONS
};
//D:8003F584
u16 mBtnCheatBunker2[] = {
    L_TRIG |          D_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG |          L_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG |          L_JPAD,
    L_TRIG |          D_CBUTTONS
};
//D:8003F598
u16 mBtnCheatStatue[] = {
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | L_JPAD,
             R_TRIG | L_JPAD,
             R_TRIG | R_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | R_JPAD
};
//D:8003F5AC
u16 mBtnCheatArchives[] = {
             R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
             R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          U_JPAD,
             R_TRIG | D_CBUTTONS
};
//D:8003F5C0
u16 mBtnCheatStreets[] = {
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG |          U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | L_JPAD,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          D_JPAD
};
//D:8003F5D4
u16 mBtnCheatDepot[] = {
    L_TRIG |          D_JPAD,
    L_TRIG |          D_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG | R_TRIG | R_JPAD,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          D_JPAD,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG |          U_JPAD
};
//D:8003F5E8
u16 mBtnCheatTrain[] = {
             R_TRIG | L_JPAD,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | R_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          U_JPAD,
    L_TRIG |          U_CBUTTONS
};
//D:8003F5FC
u16 mBtnCheatJungle[] = {
             R_TRIG | D_CBUTTONS ,
             R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
             R_TRIG | R_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | U_JPAD,
             R_TRIG | L_CBUTTONS ,
             R_TRIG | U_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD
};
//D:8003F610
u16 mBtnCheatControl[] = {
    L_TRIG |          D_CBUTTONS ,
             R_TRIG | D_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | R_CBUTTONS ,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | L_JPAD,
             R_TRIG | L_JPAD,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS
};
//D:8003F624
u16 mBtnCheatCaverns[] = {
    L_TRIG |          D_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG |          R_JPAD,
             R_TRIG | U_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
             R_TRIG | U_JPAD,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG |          U_JPAD,
             R_TRIG | L_CBUTTONS
};
//D:8003F638
u16 mBtnCheatCradle[] = {
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          L_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          D_JPAD,
    L_TRIG |          U_CBUTTONS ,
    L_TRIG |          D_JPAD,
             R_TRIG | R_JPAD,
             R_TRIG | U_CBUTTONS ,
    L_TRIG |          L_CBUTTONS ,
             R_TRIG | R_JPAD
};
//D:8003F64C
u16 mBtnCheatAztek[] = {
             R_TRIG | D_CBUTTONS ,
             R_TRIG | L_JPAD,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          D_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | U_CBUTTONS  ,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG |          L_CBUTTONS
};
//D:8003F660
u16 mBtnCheatEgypt[] = {
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          D_JPAD,
             R_TRIG | R_JPAD,
             R_TRIG | U_JPAD,
    L_TRIG |          D_JPAD,
    L_TRIG |          L_JPAD,
    L_TRIG |          R_CBUTTONS ,
    L_TRIG | R_TRIG | R_CBUTTONS  ,
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | A_BUTTON,
    L_TRIG | R_TRIG | B_BUTTON,
    L_TRIG | R_TRIG | A_BUTTON,
    L_TRIG | R_TRIG | B_BUTTON
};
//D:8003F67C
u16 mBtnCheatPaintballMod[] = {
    L_TRIG |          U_JPAD,
                      U_CBUTTONS,
             R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          U_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG |          D_CBUTTONS
};
//D:8003F690
u16 mBtnCheatInvincible2[] = {
             R_TRIG | L_JPAD,
    L_TRIG |          D_JPAD,
                      L_JPAD,
                      U_JPAD,
                      D_JPAD,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG |          L_CBUTTONS
};
//D:8003F6A4
u16 mBtnCheatDKMode[] = {
    L_TRIG | R_TRIG | U_JPAD,
                      R_CBUTTONS,
             R_TRIG | L_JPAD,
             R_TRIG | U_JPAD,
                      U_JPAD,
             R_TRIG | R_JPAD,
                      U_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS
};
//D:8003F6B8
u16 mBtnCheat2xGL[] = {
             R_TRIG | D_JPAD,
             R_TRIG | U_JPAD,
                      R_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          R_JPAD,
             R_TRIG | L_JPAD,
                      L_JPAD,
                      D_JPAD,
                      U_JPAD,
             R_TRIG | D_CBUTTONS
};
//D:8003F6CC
u16 mBtnCheat2xRL[] = {
             R_TRIG | R_JPAD,
    L_TRIG |          U_JPAD,
                      D_JPAD,
                      D_JPAD,
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          L_JPAD,
    L_TRIG |          L_CBUTTONS ,
             R_TRIG | U_JPAD,
             R_TRIG | D_JPAD,
             R_TRIG | L_CBUTTONS
};
//D:8003F6E0
u16 mBtnCheatTurboMode[] = {
    L_TRIG |          D_JPAD,
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | U_JPAD,
             R_TRIG | D_CBUTTONS ,
                      L_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          D_CBUTTONS ,
                      U_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          R_JPAD
};
//D:8003F6F4
u16 mBtnCheatNoRadar[] = {
             R_TRIG | U_JPAD,
                      D_CBUTTONS,
                      L_CBUTTONS,
                      U_CBUTTONS,
    L_TRIG |          D_JPAD,
             R_TRIG | U_JPAD,
                      L_CBUTTONS,
                      R_JPAD,
             R_TRIG | L_JPAD,
             R_TRIG | R_JPAD
};
//D:8003F708
u16 mBtnCheatTinyBond[] = {
    L_TRIG | R_TRIG | D_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          D_CBUTTONS ,
                      L_JPAD,
             R_TRIG | L_CBUTTONS ,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
                      R_JPAD,
                      D_JPAD,
             R_TRIG | D_CBUTTONS ,
             R_TRIG | R_JPAD
};
//D:8003F71C
u16 mBtnCheat2xTKnives[] = {
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          L_JPAD,
                      U_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
                      R_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
             R_TRIG | D_JPAD,
             R_TRIG | L_JPAD,
             R_TRIG | L_CBUTTONS
};
//D:8003F730
u16 mBtnCheatFastAnimation[] = {
    L_TRIG |          D_CBUTTONS ,
    L_TRIG |          L_CBUTTONS ,
                      D_CBUTTONS,
                      R_CBUTTONS,
                      L_CBUTTONS,
    L_TRIG | R_TRIG | R_JPAD,
                      R_CBUTTONS,
    L_TRIG | R_TRIG | U_JPAD,
             R_TRIG | L_CBUTTONS ,
    L_TRIG |          L_JPAD
};
//D:8003F744
u16 mBtnCheatBondInvisible[] = {
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          L_CBUTTONS ,
             R_TRIG | L_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG |          R_JPAD,
                      L_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          D_JPAD
};
//D:8003F758
u16 mBtnCheatEnemyRL[] = {
    L_TRIG | R_TRIG | D_CBUTTONS  ,
                      L_CBUTTONS,
             R_TRIG | D_CBUTTONS ,
                      D_CBUTTONS,
                      D_CBUTTONS,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG | R_TRIG | U_JPAD,
                      D_CBUTTONS,
             R_TRIG | U_JPAD,
    L_TRIG |          U_JPAD
};
//D:8003F76C
u16 mBtnCheatSlowAnimation[] = {
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | L_JPAD,
                      R_CBUTTONS,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG |          D_JPAD,
                      L_CBUTTONS,
                      U_CBUTTONS
};
//D:8003F780
u16 mBtnCheatSilverPPK[] = {
    L_TRIG |          L_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | D_JPAD,
                      D_CBUTTONS,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | L_JPAD
};
//D:8003F794
u16 mBtnCheat2xHKnives[] = {
             R_TRIG | D_CBUTTONS ,
    L_TRIG |          R_JPAD,
             R_TRIG | L_CBUTTONS ,
             R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | U_JPAD,
    L_TRIG |          D_JPAD,
             R_TRIG | L_JPAD,
    L_TRIG |          R_JPAD,
    L_TRIG |          L_CBUTTONS
};
//D:8003F7A8
u16 mBtnCheatInfinitAmmo[] = {
    L_TRIG |          L_CBUTTONS ,
    L_TRIG | R_TRIG | R_JPAD,
                      R_CBUTTONS,
                      L_CBUTTONS,
             R_TRIG | L_JPAD,
    L_TRIG |          D_CBUTTONS ,
    L_TRIG | R_TRIG | L_JPAD,
    L_TRIG | R_TRIG | D_CBUTTONS  ,
    L_TRIG |          U_JPAD,
                      R_CBUTTONS
};
//D:8003F7BC
u16 mBtnCheat2xFNP90[] = {
                      U_JPAD,
                      R_JPAD,
    L_TRIG |          L_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          U_JPAD,
    L_TRIG |          L_CBUTTONS ,
    L_TRIG |          L_JPAD,
                      R_CBUTTONS,
                      U_CBUTTONS,
    L_TRIG | R_TRIG | D_JPAD
};
//D:8003F7D0
u16 mBtnCheatGoldPPK[] = {
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | D_JPAD,
    L_TRIG |          U_JPAD,
    L_TRIG | R_TRIG | D_JPAD,
                      U_CBUTTONS,
             R_TRIG | U_JPAD,
    L_TRIG | R_TRIG | R_JPAD,
    L_TRIG |          L_JPAD,
                      D_JPAD,
    L_TRIG |          D_CBUTTONS
};
//D:8003F7E4
u16 mBtnCheat2xLaser[] = {
    L_TRIG |          R_JPAD,
    L_TRIG | R_TRIG | L_CBUTTONS  ,
    L_TRIG |          D_JPAD,
             R_TRIG | L_JPAD,
             R_TRIG | D_JPAD,
    L_TRIG |          R_JPAD,
                      U_CBUTTONS,
                      R_JPAD,
             R_TRIG | R_JPAD,
    L_TRIG | R_TRIG | U_JPAD
};
//D:8003F7F8
u16 mBtnCheatUnlockAllGuns[] = {
                      D_JPAD,
                      L_JPAD,
                      U_CBUTTONS,
                      R_JPAD,
    L_TRIG |          D_JPAD,
    L_TRIG |          L_JPAD,
    L_TRIG |          U_JPAD,
                      L_CBUTTONS,
                      L_JPAD,
                      D_CBUTTONS
};
#pragma endregion

/**
 * Address 0x8003F80C.
 */
CheatInfo g_CheatInfo[] = {
    {          CHEAT_EXTRA_MP_CHARS,  0xA, 0, 0, mBtnCheatExtraMPChars,                                                        0, 0,  /* 0x31 */                     CHEAT_MASK_GLOBAL | CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS},
    {           CHEAT_INVINCIBILITY,  0xA, 0, 0, mBtnCheatInvincibility,       getStringID(LMISC, MISC_STR_00_INVINCIBLE       ), 0,  /* 0x06 */                                                         CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {                 CHEAT_ALLGUNS,  0xA, 0, 0, mBtnCheatAllGuns,             getStringID(LMISC, MISC_STR_01_ALLGUNS          ), 0,  /* 0x02 */                                                                             CHEAT_MASK_SPGAME},
    {                 CHEAT_MAXAMMO,  0xA, 0, 0, mBtnCheatMaxAmmo,                                                             0, 0,  /* 0x16 */                                         CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {              CHEAT_DEBUG_UNK5,  0xA, 0, 0, mBtnCheatInvalid,           /*getStringID(LMISC, MISC_STR_UNK5             )*/0, 0,  /* 0x16 */                                         CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {CHEAT_DEACTIVATE_INVINCIBILITY,  0xA, 0, 0, mBtnCheatDeactivateInvincibilityMulti,                                        0, 0,  /* 0x34 */                     CHEAT_MASK_GLOBAL | CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME},
    {                CHEAT_LINEMODE,  0xA, 0, 0, mBtnCheatLineMode,            getStringID(LMISC, MISC_STR_37_LINEMODE         ), 0,  /* 0x66 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {               CHEAT_2X_HEALTH,    0, 0, 0,                0,                                                             0, 0,  /* 0x16 */                                         CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {                CHEAT_2X_ARMOR,    0, 0, 0,                0,                                                             0, 0,  /* 0x16 */                                         CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {            CHEAT_INVISIBILITY,  0xA, 0, 0, mBtnCheatInvisibility,        getStringID(LMISC, MISC_STR_04_BONDINVISIBLE    ), 0,  /* 0x62 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                                     CHEAT_MASK_SPGAME},
    {           CHEAT_INFINITE_AMMO,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_06_INFINITAMMO      ), 0,  /* 0x66 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {                 CHEAT_DK_MODE,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_07_DKMODE           ), 0,  /* 0x26 */                     CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {           CHEAT_EXTRA_WEAPONS,    0, 0, 0,                0,                                                             0, 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {               CHEAT_TINY_BOND,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_08_TINYBOND         ), 0,  /* 0x02 */                                                                             CHEAT_MASK_SPGAME},
    {               CHEAT_PAINTBALL,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_38_PAINTBALLMODE    ), 0,  /* 0x66 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {              CHEAT_10X_HEALTH,    0, 0, 0,                0,                                                             0, 0,  /* 0x16 */                                         CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {                  CHEAT_MAGNUM,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_0A_MAGNUM           ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {                   CHEAT_LASER,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_0B_LASER            ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {              CHEAT_GOLDEN_GUN,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_0C_GOLDENGUN        ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {              CHEAT_SILVER_PP7,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_0D_SILVERPPK        ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {                CHEAT_GOLD_PP7,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_0E_GOLDPPK          ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {               CHEAT_BONDPHASE,  0xA, 0, 0, mBtnCheatBondPhase,                                                           0, 0,  /* 0x12 */                                                         CHEAT_MASK_MPGAME},
    {             CHEAT_NO_RADAR_MP,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_43_NORADAR          ), 0,  /* 0x64 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME},
    {              CHEAT_TURBO_MODE,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_40_TURBOMODE        ), 0,  /* 0x66 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL |                 CHEAT_MASK_MPGAME | CHEAT_MASK_SPGAME},
    {               CHEAT_DEBUG_POS,    0, 0, 0,                0,                                                             0, 0,  /* 0x20 */                     CHEAT_MASK_GLOBAL},
    {          CHEAT_FAST_ANIMATION,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_41_FASTANIMATION    ), 0,  /* 0x72 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL | CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {          CHEAT_SLOW_ANIMATION,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_42_SLOWANIMATION    ), 0,  /* 0x72 */ CHEAT_MASK_TOGGLE | CHEAT_MASK_GLOBAL | CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {           CHEAT_ENEMY_ROCKETS,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_39_ENEMYROCKETS     ), 0,  /* 0x01 */ CHEAT_MASK_MENUS},
    {      CHEAT_2X_ROCKET_LAUNCHER,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3A_2XROCKETLAUNCHER ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {     CHEAT_2X_GRENADE_LAUNCHER,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3B_2XGRENADELAUNCHER), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {                CHEAT_2X_RCP90,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3C_2XFNP90          ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {       CHEAT_2X_THROWING_KNIFE,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3D_2XTHROWINGKNIFE  ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {        CHEAT_2X_HUNTING_KNIFE,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3E_2XHUNTINGKNIFE   ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},
    {                CHEAT_2X_LASER,    0, 0, 0,                0,             getStringID(LMISC, MISC_STR_3F_2XLASER          ), 0,  /* 0x12 */                                         CHEAT_MASK_SHOW_TEXT |                     CHEAT_MASK_SPGAME},

    {        CHEAT_UNLOCK_PAINTBALL,  0xA, 0, 0, mBtnCheatPaintballMod,                       0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {       CHEAT_UNLOCK_INVINCIBLE,  0xA, 0, 0, mBtnCheatInvincible2,                        0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {           CHEAT_UNLOCK_DKMODE,  0xA, 0, 0, mBtnCheatDKMode,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {             CHEAT_UNLOCK_2XGL,  0xA, 0, 0, mBtnCheat2xGL,                               0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {             CHEAT_UNLOCK_2XRL,  0xA, 0, 0, mBtnCheat2xRL,                               0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {            CHEAT_UNLOCK_TURBO,  0xA, 0, 0, mBtnCheatTurboMode,                          0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_NORADAR,  0xA, 0, 0, mBtnCheatNoRadar,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {             CHEAT_UNLOCK_TINY,  0xA, 0, 0, mBtnCheatTinyBond,                           0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {         CHEAT_UNLOCK_2XTKNIFE,  0xA, 0, 0, mBtnCheat2xTKnives,                          0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {             CHEAT_UNLOCK_FAST,  0xA, 0, 0, mBtnCheatFastAnimation,                      0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {            CHEAT_UNLOCK_INVIS,  0xA, 0, 0, mBtnCheatBondInvisible,                      0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_ENEMYRL,  0xA, 0, 0, mBtnCheatEnemyRL,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {             CHEAT_UNLOCK_SLOW,  0xA, 0, 0, mBtnCheatSlowAnimation,                      0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {        CHEAT_UNLOCK_SILVERPPK,  0xA, 0, 0, mBtnCheatSilverPPK,                          0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {         CHEAT_UNLOCK_2XHKNIFE,  0xA, 0, 0, mBtnCheat2xHKnives,                          0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_INFAMMO,  0xA, 0, 0, mBtnCheatInfinitAmmo,                        0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {           CHEAT_UNLOCK_2XFNP0,  0xA, 0, 0, mBtnCheat2xFNP90,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_GOLDPPK,  0xA, 0, 0, mBtnCheatGoldPPK,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_2XLASER,  0xA, 0, 0, mBtnCheat2xLaser,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu
    {          CHEAT_UNLOCK_ALLGUNS,  0xA, 0, 0, mBtnCheatUnlockAllGuns,                      0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at cheat menu

    {              CHEAT_UNLOCK_DAM,  0xA, 0, 0, mBtnCheatDam,                                0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {         CHEAT_UNLOCK_FACILITY,  0xA, 0, 0, mBtnCheatFacility,                           0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {           CHEAT_UNLOCK_RUNWAY,  0xA, 0, 0, mBtnCheatRunway,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_SURFACE,  0xA, 0, 0, mBtnCheatSurface,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {           CHEAT_UNLOCK_BUNKER,  0xA, 0, 0, mBtnCheatBunker,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {             CHEAT_UNLOCK_SILO,  0xA, 0, 0, mBtnCheatSilo,                               0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_FRIGATE,  0xA, 0, 0, mBtnCheatFrigate,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {         CHEAT_UNLOCK_SURFACE2,  0xA, 0, 0, mBtnCheatSurface2,                           0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_BUNKER2,  0xA, 0, 0, mBtnCheatBunker2,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {           CHEAT_UNLOCK_STATUE,  0xA, 0, 0, mBtnCheatStatue,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {         CHEAT_UNLOCK_ARCHIVES,  0xA, 0, 0, mBtnCheatArchives,                           0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_STREETS,  0xA, 0, 0, mBtnCheatStreets,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {            CHEAT_UNLOCK_DEPOT,  0xA, 0, 0, mBtnCheatDepot,                              0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {            CHEAT_UNLOCK_TRAIN,  0xA, 0, 0, mBtnCheatTrain,                              0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {           CHEAT_UNLOCK_JUNGLE,  0xA, 0, 0, mBtnCheatJungle,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_CONTROL,  0xA, 0, 0, mBtnCheatControl,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {          CHEAT_UNLOCK_CAVERNS,  0xA, 0, 0, mBtnCheatCaverns,                            0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {           CHEAT_UNLOCK_CRADLE,  0xA, 0, 0, mBtnCheatCradle,                             0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {            CHEAT_UNLOCK_AZTEK,  0xA, 0, 0, mBtnCheatAztek,                              0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {            CHEAT_UNLOCK_EGYPT,  0xA, 0, 0, mBtnCheatEgypt,                              0, 0,  /* 0x11 */ CHEAT_MASK_SHOW_TEXT | CHEAT_MASK_MENUS}, //at mission select
    {0}
};



// rodata

// forward declarations
// Private Functions?

s32 cheatButtonCountBitsSet(u16 bits);
void cheatTryActivateFromInputBuffer(void);
void cheatButtonHandleCheatsTurnedOn(CHEAT_ID cheat);
void cheatButtonHandleCheatsTurnedOff(CHEAT_ID cheat_id);
bool cheatCheckIfMPCheat(CHEAT_ID cheat_id);
void cheatButtonSetDkMode(CHEAT_ID cheat_id);

// end forward declarations




/**
 * Address 0x7F091740.
 */
s32 cheatButtonCountBitsSet(u16 bits)
{
    s32 count;

    for (count = 0; (u32)bits != 0; bits >>= 1)
    {
        if (bits & 1)
        {
            count++;
        }
    }

    return count;
}





/**
 * Address 0x7F09177C.
 */
void cheatTryActivateFromInputBuffer(void)
{
    CheatInfo *cheatInfo = &g_CheatInfo[0];
    s32 applicableMask;
    s32 inputBufferIndex;
    s32 cheatButtonIndex;
    bool foundCheat = FALSE;

    if (lvlGetCurrentStageToLoad() == LEVELID_TITLE)
    {
        applicableMask = CHEAT_MASK_MENUS;
    }
    else
    {
        applicableMask = (getPlayerCount() == 1) ? CHEAT_MASK_SPGAME : CHEAT_MASK_MPGAME;
    }

    // Iterate through all cheats until one is activated or all are checked
    for (; cheatInfo->cheat_id != CHEAT_UNUSED && !foundCheat; cheatInfo++)
    {
        // Only check cheats that require button input
        if (cheatInfo->requiredInputCount > 0)
        {
            // Check if enough inputs have been entered and cheat is allowed in this context
            if ((g_CurrentPlayer->cheatInputCount >= cheatInfo->requiredInputCount) && ((cheatInfo->maskfield & applicableMask) != 0))
            {
                inputBufferIndex = ((g_CurrentPlayer->cheatInputBufferIndex - cheatInfo->requiredInputCount) + CHEAT_INPUT_BUFFER_SIZE) % CHEAT_INPUT_BUFFER_SIZE;

                // Check if the input buffer matches the cheat code sequence
                cheatButtonIndex=0;
                for (; cheatButtonIndex < cheatInfo->requiredInputCount; cheatButtonIndex++)
                {
                    if (g_CurrentPlayer->cheatInputBuffer[inputBufferIndex] == cheatInfo->cheatbuttons[cheatButtonIndex])
                    {
                        inputBufferIndex = (s32) (inputBufferIndex + 1) % CHEAT_INPUT_BUFFER_SIZE;
                        continue;
                    }

                    break;
                }

                // If all buttons matched, activate or deactivate the cheat
                if (cheatButtonIndex == cheatInfo->requiredInputCount)
                {
                    // Reset input count
                    g_CurrentPlayer->cheatInputCount = 0;

                    if (!cheatIsActive((s32) cheatInfo->cheat_id) || ((cheatInfo->maskfield & CHEAT_MASK_SHOW_TEXT) != 0))
                    {
                        cheatButtonHandleCheatsTurnedOn(cheatInfo->cheat_id);
                    }
                    else
                    {
                        cheatButtonHandleCheatsTurnedOff(cheatInfo->cheat_id);
                    }
                }
            }
        }
    }
}



/**
 * Address 0x7F09193C.
 */
void cheat_buttons_mp_related(void)
{
    u16 currentButtons;
    u16 buttonsPressedThisFrame;
    u16 triggerButtons;

    // Get current and newly pressed buttons for this frame
    currentButtons = joyGetButtons(get_cur_playernum(), ANY_BUTTON);
    buttonsPressedThisFrame = joyGetButtonsPressedThisFrame(get_cur_playernum(), ANY_BUTTON);

    // Seperately check triggers
    triggerButtons = (currentButtons & (L_TRIG | R_TRIG));
    currentButtons &= ~(triggerButtons);
    buttonsPressedThisFrame &= ~(triggerButtons);

    // Only process if a button was pressed this frame
    if (buttonsPressedThisFrame != 0)
    {
        // Only allow single button combos (excluding triggers)
        if ((cheatButtonCountBitsSet(buttonsPressedThisFrame) == 1) && ((cheatButtonCountBitsSet(currentButtons) == 1)))
        {
            // Store the cheat input in the buffer
            g_CurrentPlayer->cheatInputBuffer[g_CurrentPlayer->cheatInputBufferIndex] = buttonsPressedThisFrame | triggerButtons;
            g_CurrentPlayer->cheatInputBufferIndex =  (g_CurrentPlayer->cheatInputBufferIndex + 1) % CHEAT_INPUT_BUFFER_SIZE;

            if ((s32) g_CurrentPlayer->cheatInputCount < CHEAT_INPUT_BUFFER_SIZE)
            {
                g_CurrentPlayer->cheatInputCount += 1;
            }
        }
        else
        {
            g_CurrentPlayer->cheatInputCount = 0;
        }
    }

    cheatTryActivateFromInputBuffer();
}



/**
 * true if param is CHEAT_ENEMY_ROCKETS
 *
 * Address 7F091A5C.
 */
bool cheatIsEnemyRockets(CHEAT_ID id)
{
    if (id == CHEAT_ENEMY_ROCKETS) {
        return TRUE;
    }
    return FALSE;
}






/**
 * true if param is MP cheat
 *
 * Address 0x7F091A78.
 */
bool cheatCheckIfMPCheat(CHEAT_ID cheat_id)
{
    if ((g_CheatInfo[cheat_id - 1].maskfield & CHEAT_MASK_MPGAME) == CHEAT_MASK_MPGAME)
    {
        return TRUE;
    }

    return FALSE;
}



#include "trucos/parte_02_cheatButtonTurnOnCheatForPlayers.inc.c"
