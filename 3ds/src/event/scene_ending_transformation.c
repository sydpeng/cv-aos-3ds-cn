#include "scene_ending_transformation.h"
#include "oam.h"
#include "palette.h"
#include "scene_ending.h"
#include "data/data_118B48.h"
/* EventSceneEnding_UpdateTransformation: multi-phase scene transition with per-scanline affine distortion.
   Built without -f2003-patch; the callback table of emitCenter is this file's
   .rodata and is linked at 0x08118B34. */
#include "core.h"
#include "event_scene_ending.h"
#include "bg_and_collision.h"
#include "structs/ewram.h"
#include "gba.h"
#include "syscalls.h"
#include <string.h>
#include "sound.h"

extern void EventSceneEnding_SpawnOrbitRing(struct EwramData_EntityData *,s16,s16);
static inline void emitCenter(s16 x,s16 y,u32 index)
{
    EntityFunc callbacks[5]={EventSceneEndingEmitterA_Update,EventSceneEndingEmitterB_Update,EventSceneEndingEmitterC_Update,EventSceneEndingEmitterD_Update,EventSceneEndingEmitterE_Update};
    struct EwramData_EntityData *child=EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST,callbacks[index]);
    if(child){child->posX.part16.integer=x;child->posY.part16.integer=y;}
}
#define EMIT_CENTER(index) emitCenter(entity->ext.event30.centerX,entity->ext.event30.centerY,index)
#define FLASH(from,to,duration) do { \
    BgPalette_StartColorFade(31,31,31,from,to,duration); \
    ObjPalette_StartColorFade(31,31,31,from,to,duration); \
} while(0)
#define DRAW_ROWS(xoffset) do { \
    for(line=0;line<160;line++) { \
        src.texX=0x8000;src.texY=0x8000; \
        src.scrX=entity->ext.event30.centerX+(xoffset);src.scrY=entity->ext.event30.centerY-line; \
        src.sx=entity->ext.event30.scale;src.sy=entity->ext.event30.scaleY;src.alpha=(u8)entity->ext.event30.angle<<8; \
        BgAffineSet(&src,out,1);out++; \
    } \
} while(0)
void EventSceneEnding_UpdateTransformation(struct EwramData_EntityData *entity)
{
    struct BgAffineDstData *out=(struct BgAffineDstData *)&gEwramData->hBlankEffect.hBlankBuffer[1-gEwramData->hBlankEffect.currentBuffer];
    s32 displacement=0;
    s32 dx=0,dy=0;
    s32 line;
    struct BgAffineSrcData src;
    HBlankEffectSetup(0,160,16,REG_BG2PA);
    switch(entity->ext.event30.phase)
    {
    case 0:
        if(entity->ext.event30.phaseInit==0)
        {
            entity->ext.event30.centerX=184;entity->ext.event30.centerY=112;
            entity->ext.event30.scale=176;entity->ext.event30.scaleY=176;entity->ext.event30.angle=0;
            entity->posX.part16.integer=entity->ext.event30.centerX;
            entity->posY.part16.integer=entity->ext.event30.centerY;
            ObjPalette_LoadRange(sEventSceneEndingTransformationPalette,0,1,14);
            entity->basePalette=14;
            entity->ext.event30.timer=16;entity->ext.event30.phaseInit++;
        }
        DRAW_ROWS(displacement);
        if(--entity->ext.event30.timer==-1)
        {PlaySong(358);entity->ext.event30.timer=0;entity->ext.event30.phase+=2;entity->ext.event30.phaseInit=0;}
        break;
    case 2:
        if(entity->ext.event30.phaseInit==0)
        {
            entity->ext.event30.timer=670;entity->ext.event30.phaseInit++;
            EventSceneEnding_CreateCenterEffect(entity);EventSceneEnding_CreateHalo(entity);entity->timer=1;
        }
        if(entity->ext.event30.timer>255)
        {
            entity->ext.event30.jitterX=1-(RandomNumberGenerator()%2);
            entity->ext.event30.jitterY=1-(RandomNumberGenerator()%2);
        }
        else
        {
            entity->ext.event30.jitterX=2-(RandomNumberGenerator()%4);
            entity->ext.event30.jitterY=2-(RandomNumberGenerator()%4);
        }
        for(line=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;
            src.scrX=entity->ext.event30.centerX;src.scrY=entity->ext.event30.centerY-line;
            if(entity->ext.event30.timer&1)
            {src.scrX+=entity->ext.event30.jitterX;src.scrY+=entity->ext.event30.jitterY;}
            else {entity->ext.event30.jitterX=0;entity->ext.event30.jitterY=0;}
            src.sx=entity->ext.event30.scale;src.sy=entity->ext.event30.scaleY;src.alpha=(u8)entity->ext.event30.angle<<8;
            BgAffineSet(&src,out,1);out++;
        }
        if(entity->ext.event30.timer==510){EMIT_CENTER(2);}
        if(entity->ext.event30.timer==287){EMIT_CENTER(1);EMIT_CENTER(2);entity->timer=1;}
        if(entity->ext.event30.timer==255){FLASH(0,0x10000,16);}
        else if(entity->ext.event30.timer==239){FLASH(0,0x10000,32);}
        if(entity->ext.event30.timer >= 161 && entity->ext.event30.timer <= 254)
        {
            s32 next=(u8)entity->ext.event30.angle-1;
            if((u8)next>247)
            {
                if(entity->ext.event30.timer%entity->timer==0){entity->ext.event30.angle=next;entity->timer++;}
            }
            else if(entity->ext.event30.timer%16==0)entity->ext.event30.angle=next;
        }
        if(entity->ext.event30.timer==192){EMIT_CENTER(3);entity->timer=1;}
        if(entity->ext.event30.timer==160){FLASH(0,0x10000,16);}
        else if(entity->ext.event30.timer==152){FLASH(0,0x10000,32);}
        if(entity->ext.event30.timer<160)
        {
            if(entity->ext.event30.timer>156)entity->ext.event30.angle++;
            else if(entity->ext.event30.timer%32==0){entity->ext.event30.angle++;entity->timer++;}
        }
        if(entity->ext.event30.timer%16==0 && (u16)entity->ext.event30.scale!=208){entity->ext.event30.scale++;entity->ext.event30.scaleY++;}
        if((s16)(entity->ext.event30.timer%25)==0 && entity->ext.event30.centerX>120)entity->ext.event30.centerX--;
        if((s16)(entity->ext.event30.timer%50)==0 && entity->ext.event30.centerY>80)entity->ext.event30.centerY--;
        if(entity->ext.event30.timer==64){EMIT_CENTER(0);}
        if(entity->ext.event30.timer==32){FLASH(0,0x10000,32);}
        if(entity->ext.event30.timer==48){FLASH(0,0x10000,32);}
        if(--entity->ext.event30.timer==-1)
        {entity->ext.event30.timer=0;entity->timer=0;entity->ext.event30.phase++;entity->ext.event30.phaseInit=0;}
        break;
    case 3:
        if(entity->ext.event30.phaseInit==0)
        {
            entity->timer=0;EVENT30_PALETTE_TIMER(entity)=0;
            EVENT30_PALETTE_STEP(entity)=0;entity->ext.event30.phaseInit++;
        }
        DRAW_ROWS(0);
        if(entity->timer&1)
        {
            if((u16)entity->ext.event30.scale!=208){entity->ext.event30.scale++;entity->ext.event30.scaleY++;}
            else {entity->ext.event30.sweep=0;entity->ext.event30.phase=5;entity->ext.event30.phaseInit=0;}
        }
        entity->timer++;
        break;
    case 4:
    case 5:
    {
        s32 regionLine;
        if(entity->ext.event30.phaseInit==0)
        {
            EMIT_CENTER(4);FLASH(0,0x10000,255);EntityDeleteGroup(128);
            entity->ext.event30.angle=0;entity->timer=0;
            *(u8 *)&entity->enemyStatus=5;entity->ext.event30.phaseInit++;
        }
        entity->ext.event30.jitterX=0;entity->ext.event30.jitterY=0;
        if((u8)(entity->ext.event30.angle-1)>229)
        {
            dx=2-(RandomNumberGenerator()&3);dy=2-(RandomNumberGenerator()&3);
            entity->ext.event30.jitterX=dx;entity->ext.event30.jitterY=dy;
        }
        for(line=0,regionLine=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;src.scrX=entity->ext.event30.centerX;
            if(line>entity->ext.event30.centerY-84)
            {
                displacement=0;regionLine++;
                if(regionLine<80)
                {
                    if(regionLine<(u16)entity->ext.event30.sweep)displacement=(u16)entity->ext.event30.sweep-regionLine;
                    displacement*=3;src.scrX+=displacement;
                }
                else
                {
                    if(160-regionLine<(u16)entity->ext.event30.sweep)
                    {s32 amount=(u16)entity->ext.event30.sweep-160;displacement=amount+regionLine;}
                    displacement*=3;src.scrX-=displacement;
                }
            }
            src.scrY=entity->ext.event30.centerY-line;
            if(entity->ext.event30.timer&1){src.scrX+=dx;src.scrY+=dy;}
            src.sx=entity->ext.event30.scale;src.sy=entity->ext.event30.scaleY;src.alpha=(u8)entity->ext.event30.angle<<8;
            BgAffineSet(&src,out,1);out++;
        }
        if((s16)(entity->ext.event30.timer%5)==0 && entity->ext.event30.centerX>120)entity->ext.event30.centerX--;
        if((s16)(entity->ext.event30.timer%10)==0 && entity->ext.event30.centerY>80)entity->ext.event30.centerY--;
        if(entity->ext.event30.timer==30){FLASH(0x10000,0,96);}
        if(entity->ext.event30.timer==158)
        {
            s32 slot;
            FLASH(0,0x10000,64);EntityDeleteGroup(128);
            for(slot=223;slot>=0;slot--)
            {
                struct EwramData_EntityData *child=&gEwramData->entityData[slot];
                if(child->group==1){ObjAffine_Free(child->affineIndex);EntityDelete(child);}
            }
            EventSceneEnding_SpawnOrbitRing(entity,entity->ext.event30.centerX,entity->ext.event30.centerY);
        }
        if(entity->ext.event30.timer<160)
        {
            if((u16)entity->ext.event30.sweep<84 && entity->ext.event30.timer%2==0)entity->ext.event30.sweep++;
            if((s16)(entity->ext.event30.timer%5)==0 && (u8)(entity->ext.event30.angle-1)>191)entity->ext.event30.angle--;
            if((s16)(entity->ext.event30.timer%10)==0 && entity->ext.event30.timer<80)
            {
                s32 x,y;
                EventSceneEnding_SpawnDriftFragment((s32)entity->ext.event30.timer/10-((RandomNumberGenerator()&15)-136),38-(RandomNumberGenerator()&15),0,0);
                x=(s16)(128-(RandomNumberGenerator()&31)-entity->ext.event30.timer/10);
                y=(s16)(146-(RandomNumberGenerator()&31));
                EventSceneEnding_SpawnDriftFragment(x,y,1,0);
            }
            if(entity->ext.event30.timer >= 72 && entity->ext.event30.timer <= 88)
            {
                s32 x=(s16)(178-(RandomNumberGenerator()&15));
                s32 y=(s16)(128-(RandomNumberGenerator()&15));EventSceneEnding_SpawnDriftFragment(x,y,1,0);
            }
            if(entity->ext.event30.timer==96)
            {
                struct EwramData_EntityData *child=EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST,EventSceneEndingPieceEmitter_Update);
                if(child){child->posX.part16.integer=140;child->posY.part16.integer=50;child->timer=4;}
            }
            if(entity->ext.event30.timer >= 112 && entity->ext.event30.timer <= 120)
            {
                s32 x=(s16)(158-(RandomNumberGenerator()%16));
                s32 y=(s16)(112-(RandomNumberGenerator()%8));EventSceneEnding_SpawnDriftFragment(x,y,1,0);
            }
            if(entity->ext.event30.timer >= 128 && entity->ext.event30.timer <= 144 && (RandomNumberGenerator()&1)==0)
            {
                s32 x=(s16)(72-(RandomNumberGenerator()&7));
                s32 y=(s16)(78-(RandomNumberGenerator()&7));EventSceneEnding_SpawnDriftFragment(x,y,0,0);
            }
            if((entity->ext.event30.timer&3)==0 && entity->ext.event30.timer>112 && entity->ext.event30.timer<152)
            {
                s32 x,y;
                EventSceneEnding_SpawnDriftFragment((s32)entity->ext.event30.timer/10-((RandomNumberGenerator()&15)-136),78-(RandomNumberGenerator()&15),0,0);
                x=(s16)(120-(RandomNumberGenerator()&15)-entity->ext.event30.timer/10);
                y=(s16)(98-(RandomNumberGenerator()&15));EventSceneEnding_SpawnDriftFragment(x,y,1,0);
            }
        }
        else
        {
            if(entity->ext.event30.timer%2==0)
            {
                s32 next=(u8)entity->ext.event30.angle-1;
                if((u8)next>191)entity->ext.event30.angle=next;
                else
                {
                    entity->ext.event30.sweep=0;entity->ext.event30.timer=0;entity->timer=0;entity->ext.event30.phase+=2;entity->attack|=2;
                    break;
                }
            }
            if((u16)entity->ext.event30.scale+128<=16383)entity->ext.event30.scale+=128;else entity->ext.event30.scale=16384;
            if((u16)entity->ext.event30.scaleY!=0)entity->ext.event30.scaleY-=4;
        }
        entity->ext.event30.timer++;EventSceneEnding_StepPaletteTransition(entity);
        break;
    }
    case 6:
    case 7:
        DRAW_ROWS(0);
        if((u16)entity->ext.event30.scale<=65534)entity->ext.event30.scale+=1600;
        if(--entity->timer==255){entity->ext.event30.sweep=0;entity->ext.event30.phase++;entity->timer=0;}
        break;
    case 8:
        DRAW_ROWS(displacement);
        if(entity->timer==0)
        {
            s32 xScale=(u16)entity->ext.event30.scale,yScale=(u16)entity->ext.event30.scaleY;
            s32 step=384;
            if(xScale+8192<=16384)entity->ext.event30.scale=xScale+8192;else entity->ext.event30.scale=16384;
            if(yScale+step<=16384)entity->ext.event30.scaleY+=step;
            else {entity->ext.event30.scaleY=16384;entity->ext.event30.phase++;entity->timer=16;}
        }
        else entity->timer--;
        break;
    case 9:
        if(--entity->timer==255){entity->timer=0;entity->ext.event30.phase++;}
        break;
    case 10:
        DRAW_ROWS(displacement);
        if(entity->timer++&4)entity->ext.event30.scaleY=16384;else entity->ext.event30.scaleY=12288;
        break;
    }
    gEwramData->hBlankEffect.requestStart=1;
}
