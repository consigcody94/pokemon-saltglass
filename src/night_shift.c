#include "global.h"
#include "main.h"
#include "menu.h"
#include "random.h"
#include "script.h"
#include "event_data.h"
#include "string_util.h"
#include "sound.h"
#include "palette.h"
#include "constants/rgb.h"
#include "task.h"
#include "window.h"
#include "constants/songs.h"

// One field task owns the table surface until the player dismisses the result.
static const struct WindowTemplate sTable = {0, 1, 1, 28, 16, 13, 64};
static EWRAM_DATA struct {
    u8 win, mode, glass, amber, pot, result, frame, position, steps, board;
    u8 history[64];
} sGame;
static EWRAM_DATA u16 sOldPal[16];
static const u16 sTablePal[16] = {
    RGB(0,0,0),RGB(28,27,22),RGB(3,6,10),RGB(17,18,16),
    RGB(22,13,5),RGB(29,20,10),RGB(4,15,13),RGB(12,23,18),
    RGB(4,14,17),RGB(12,20,20),0,0,0,0,0,0
};
static const u8 sInk[] = {0,2,3}, sWhite[] = {0,1,2};
static void Label(u8 x,u8 y,const u8 *str, bool32 bright)
{
    AddTextPrinterParameterized3(sGame.win,FONT_SMALL,x,y,bright?sWhite:sInk,TEXT_SKIP_DRAW,str);
}
static void Box(u8 x,u8 y,u8 w,u8 h,u8 color)
{
    FillWindowPixelRect(sGame.win,color,x,y,w,h);
}
static void Number(u8 x,u8 y,u32 n)
{
    u8 str[6];
    ConvertIntToDecimalStringN(str,n,STR_CONV_MODE_LEFT_ALIGN,3);
    Label(x,y,str,FALSE);
}
static u8 Walls(void){return sGame.board ? 5 : 6;}
static u8 Reef(void){return sGame.board ? 11 : 9;}
static u8 Berth(void){return sGame.board ? 2 : 15;}
enum
{
    CUE_BAR_X = 15,
    CUE_START = 70,
    CUE_WIDTH = 35,
};

// The gauge is presented every other tick. Judge the needle the player saw,
// not its still-undrawn position between updates.
static u8 CueNeedleX(u8 frame)
{
    return (frame & ~7) / 2;
}

static bool32 IsFanOpen(u8 frame)
{
    u8 center = CueNeedleX(frame) + 1;
    return center >= CUE_START && center < CUE_START + CUE_WIDTH;
}

static void Fan(void)
{
    bool32 open = IsFanOpen(sGame.frame);
    u8 i;
    Box(157, 33, 48, 38, 1);
    for (i = 0; i < 32; i++)
    {
        u8 span = open ? (32 - i) * 2 / 3 : (32 - i) / 4;
        Box(181 - span, 34 + i, 2 * span + 1, 1, i < 3 ? 4 : 9);
        if (span > 1)
        {
            Box(181 - span, 34 + i, 1, 1, 8);
            Box(181 + span, 34 + i, 1, 1, 8);
            Box(181 - span / 2, 34 + i, 1, 1, 8);
            Box(181 + span / 2, 34 + i, 1, 1, 8);
        }
    }
    Box(180, 64, 3, 6, 4);
}

static void Gauge(void)
{
    Box(CUE_BAR_X, 48, 131, 27, 1);
    Box(CUE_BAR_X, 53, 128, 16, 3);
    Box(CUE_BAR_X + CUE_START, 53, CUE_WIDTH, 16, 6);
    Box(CUE_BAR_X + CueNeedleX(sGame.frame), 48, 3, 27, 2);
}
static void Paint(void)
{
    u8 i;
    FillWindowPixelBuffer(sGame.win,PIXEL_FILL(1));
    Box(0,0,224,19,2); Box(0,18,224,2,8);
    Label(6,2,sGame.mode==0?COMPOUND_STRING("01   UNDERTOW"):sGame.mode==1?COMPOUND_STRING("02   LOCKMASTER"):COMPOUND_STRING("03   THE BLUE HOUR"),TRUE);
    Label(159,2,COMPOUND_STRING("TALCLOCK"),TRUE);
    if(sGame.mode==0){
        Label(7,24,COMPOUND_STRING("GLASS  +1"),FALSE);Label(84,24,COMPOUND_STRING("AMBER  +2"),FALSE);Label(165,24,COMPOUND_STRING("FAULT"),FALSE);
        for(i=0;i<sGame.glass+sGame.amber+(sGame.result==1?1:2);i++){
            u8 x=8+i*23,c=i<sGame.glass?8:i<sGame.glass+sGame.amber?4:2;
            Box(x,47,17,11,c);Box(x+3,45,11,15,c);
            if(c==2){Label(x+5,44,COMPOUND_STRING("!"),TRUE);}
            else {Box(x+4,49,8,2,1);if(c==4)Box(x+4,53,8,2,1);}
        }
        Label(8,70,COMPOUND_STRING("POT"),FALSE);Number(37,70,sGame.pot);
        if (!sGame.result){Label(87,70,COMPOUND_STRING("Fault risk: 2 in"),FALSE);Number(164,70,sGame.glass+sGame.amber+2);}
        else Label(116,70,COMPOUND_STRING("A / B: finish"),FALSE);
        Label(8,96,sGame.result==1?COMPOUND_STRING("FAULT!  The tide took the pot."):sGame.result==2?COMPOUND_STRING("Banked. The lock is clear."):COMPOUND_STRING("A: draw a chip     B: bank the pot"),FALSE);
    }else if(sGame.mode==1){
        for(i=0;i<16;i++){
            u8 x=8+(i%4)*22,y=24+(i/4)*20;
            Box(x,y,21,19,(i==Walls()||i==Reef())?2:i==Berth()?6:9);
            if(i==Walls()||i==Reef()){Box(x+2,y+4,16,2,3);Box(x+5,y+10,13,2,3);Box(x+3,y+15,8,1,3);}
            else if(i!=Berth()){Box(x+3,y+4,7,1,8);Box(x+10,y+3,4,1,8);Box(x+6,y+15,5,1,8);}
            if(i==Berth())Label(x+6,y+2,COMPOUND_STRING("D"),TRUE);
            if(i==sGame.position){Box(x+3,y+10,15,4,2);Box(x+6,y+6,8,4,1);Box(x+10,y+3,2,4,4);}
        }
        Label(106,26,sGame.board?COMPOUND_STRING("EAST LOCK"):COMPOUND_STRING("WEST LOCK"),FALSE);
        Label(106,44,COMPOUND_STRING("Tilt with the D-pad."),FALSE);
        Label(106,60,COMPOUND_STRING("Slide to a stop on D."),FALSE);
        Label(106,81,COMPOUND_STRING("Moves:"),FALSE);Number(150,81,sGame.steps);
        Label(8,106,sGame.result?COMPOUND_STRING("Docked!   A: collect a ferry token"):COMPOUND_STRING("B: undo a move       START: leave"),FALSE);
    }else{
        Label(9,25,COMPOUND_STRING("FROSLASS'S FAN"),FALSE);
        Fan();Gauge();
        if (sGame.result == 2)
            Label(9, 82, COMPOUND_STRING("On cue! Not a painted elbow in sight."), FALSE);
        else if (sGame.result == 1 && CueNeedleX(sGame.frame) < CUE_START)
            Label(9, 82, COMPOUND_STRING("Early bow! The glacier takes a bow too."), FALSE);
        else if (sGame.result == 1)
            Label(9, 82, COMPOUND_STRING("Late bell! Froslass bows again."), FALSE);
        else
            Label(9, 82, COMPOUND_STRING("Ring when Froslass opens her fan."), FALSE);
        Label(9,104,sGame.result?COMPOUND_STRING("A: curtain call"):COMPOUND_STRING("A: ring the bell      B: leave"),FALSE);
    }
    PutWindowTilemap(sGame.win);CopyWindowToVram(sGame.win,COPYWIN_FULL);
}
static void Finish(u8 id,u16 value)
{
    gSpecialVar_Result=value;
    ClearStdWindowAndFrameToTransparent(sGame.win,TRUE);RemoveWindow(sGame.win);
    LoadPalette(sOldPal,13*16,32);DestroyTask(id);ScriptContext_Enable();
}
static void Play(u8 id)
{
    u16 key=gMain.newKeys;
    if(sGame.result){
        if(key&(A_BUTTON|B_BUTTON))Finish(id,sGame.mode==0?(sGame.result==2?sGame.pot:0):sGame.mode==1?1:sGame.result);
        return;
    }
    if(sGame.mode==0){
        if(key&A_BUTTON){
            u8 draw=RandomUniform(RNG_NONE,0,sGame.glass+sGame.amber+1);
            if(draw<sGame.glass){sGame.glass--;sGame.pot++;}
            else if(draw<sGame.glass+sGame.amber){sGame.amber--;sGame.pot+=2;}
            else {sGame.result=1;sGame.pot=0;}
        }else if(key&B_BUTTON)sGame.result=2;else return;
    }else if(sGame.mode==1){
        int p=sGame.position,x=p%4,y=p/4,dx=0,dy=0;
        if(key&START_BUTTON){Finish(id,0);return;}
        if(key&B_BUTTON){if(!sGame.steps)return;sGame.position=sGame.history[--sGame.steps];}
        else{
            if(key&DPAD_UP)dy=-1;else if(key&DPAD_DOWN)dy=1;else if(key&DPAD_LEFT)dx=-1;else if(key&DPAD_RIGHT)dx=1;else return;
            while(x+dx>=0 && x+dx<4 && y+dy>=0 && y+dy<4){
                int n=(y+dy)*4+x+dx;if(n==Walls()||n==Reef())break;x+=dx;y+=dy;
            }
            if(y*4+x==p || sGame.steps>=ARRAY_COUNT(sGame.history))return;
            sGame.history[sGame.steps++]=p;sGame.position=y*4+x;
            if(sGame.position==Berth())sGame.result=2;
        }
    }else{
        if(key&B_BUTTON){Finish(id,0);return;}
        if(key&A_BUTTON)sGame.result=IsFanOpen(sGame.frame)?2:1;
        else {
            bool32 wasOpen = IsFanOpen(sGame.frame);
            sGame.frame+=4;
            if(sGame.frame%8)return;
            Gauge();CopyWindowRectToVram(sGame.win,COPYWIN_GFX,1,6,18,4);
            if(wasOpen != IsFanOpen(sGame.frame)){Fan();CopyWindowRectToVram(sGame.win,COPYWIN_GFX,19,4,7,5);}
            return;
        }
    }
    if(key)PlaySE(sGame.result==2?SE_SUCCESS:sGame.result==1?SE_FAILURE:SE_CLICK);
    Paint();
}
static void ReturnToField(u8 taskId)
{
    DestroyTask(taskId);
    ScriptContext_Enable();
}
void NightShiftTable(void)
{
    u8 win=AddWindow(&sTable);
    if(win==WINDOW_NONE){gSpecialVar_Result=gSpecialVar_0x8004==0?2:0;CreateTask(ReturnToField,80);return;}
    memset(&sGame,0,sizeof(sGame));sGame.win=win;sGame.mode=gSpecialVar_0x8004;
    sGame.glass=4;sGame.amber=3;sGame.board=gSpecialVar_0x8005&1;
    sGame.position=sGame.board?15:5;
    CpuCopy16(&gPlttBufferUnfaded[13*16],sOldPal,32);LoadPalette(sTablePal,13*16,32);SetStandardWindowBorderStyle(win,FALSE);Paint();CreateTask(Play,80);
}
