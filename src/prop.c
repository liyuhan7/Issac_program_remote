#include "common.h"
#include "prop.h"

int DoChargeProp;

void CreateProp(PropType PropType,Room* ROOM,int x,int y)
{
    switch (PropType)
    {
    case -4:
        CreateProp(rand() % (KindsOfDecoration-KindsOfCard-2) + KindsOfCard+1,ROOM,x,y);
        break;
    case -3:
        CreateProp(rand() % (KindsOfCard-KindsOfPropSpecial-1) + KindsOfPropSpecial+1,ROOM,x,y);
        break;
    case -2:
        CreateProp(rand() % (KindsOfPropSpecial-KindsOfPassivePropCommon-1) + KindsOfPassivePropCommon+1,ROOM,x,y);
        break;
    case -1:
        int PropTemp = rand() % (KindsOfPassivePropCommon-4);
        if (ROOM->type == StoreRoom)
        {
            while (PropTemp == coin)
            {
                PropTemp = rand() % (KindsOfPassivePropCommon-4);
            }
        }
        CreateProp(PropTemp,ROOM,x,y);
        return;
    case CommonBox:
        CreateCommonBox(ROOM,x,y);
        break;
    case RedBox:
        CreateRedBox(ROOM,x,y);
        break;
    case GoldenBox:
        CreateGoldenBox(ROOM,x,y);
        break;
    case WholeHeart:
        CreateWholeHeart(ROOM,x,y);
        break;
    case HalfHeart:
        CreateHalfHeart(ROOM,x,y);
        break;
    case SoulHeart:
        CreateSoulHeart(ROOM,x,y);
        break;
    case BlackHeart:
        CreateBlackHeart(ROOM,x,y);
        break;
    case coin:
        CreateCoin(ROOM,x,y);
        break;
    case key:
        CreateKey(ROOM,x,y);
        break;
    case BombProp:
        CreateBombProp(ROOM,x,y);
        break;
    case YumHeart:
        CreateYumHeart(ROOM,x,y);
        break;
    case DeathBook:
        CreateDeathBook(ROOM,x,y);
        break;
    case BrotherBobby:
        CreateBrotherBobbyProp(ROOM,x,y);
        break;
    case CricketHead:
        CreateCricketHead(ROOM,x,y);
        break;
    case HaloOfFiles:
        CreateHaloOfFilesProp(ROOM,x,y);
        break;
    case WoodenSpoon:
        CreateWoodenSpoon(ROOM,x,y);
        break;
    case SadOnion:
        CreateSadOnion(ROOM,x,y);
        break;
    case MartyrBlood:
        CreateMartyrBlood(ROOM,x,y);
        break;
    case LittleMushroom:
        CreateLittleMushroom(ROOM,x,y);
        break;
    case GuppyPaw:
        CreateGuppyPaw(ROOM,x,y);
        break;
    case MagicMushroom:
        CreateMagicMushroom(ROOM,x,y);
        break;
    case Mark:
        CreateMark(ROOM,x,y);
        break;
    case Pentagram:
        CreatePentagram(ROOM,x,y);
        break;
    case SwallowCoin:
        CreateSwallowCoin(ROOM,x,y);
        break;
    case BlindRage:
        CreateBlindRage(ROOM,x,y);
        break;
    case MysteriousCandy:
        CreateMysteriousCandy(ROOM,x,y);
        break;
    case Callus:
        CreateCallus(ROOM,x,y);
        break;
    case Fool:
        CreateCardFool(ROOM,x,y);
        break;
    case Empress:
        CreateCardEmpress(ROOM,x,y);
        break;
    case Emperor:
        CreateCardEmperor(ROOM,x,y);
        break;
    case Hierophant:
        CreateCardHierophant(ROOM,x,y);
        break;
    case Lovers:
        CreateCardLovers(ROOM,x,y);
        break;
    case Justice:
        CreateCardJustice(ROOM,x,y);
        break;
    case Pill:
        CreatePill(ROOM,x,y);
        break;
    case Cbook:
        CreateCbook(ROOM,x,y);
        break;
    default:
        break;
    }
}

static unsigned int PassiveBit(PropType type)
{
    if (type > KindsOfPassivePropCommon && type < KindsOfPropSpecial)
    {
        return 1u << (unsigned int)(type - KindsOfPassivePropCommon - 1);
    }
    return 0u;
}

static void CheckAndActivateSynergies(PropType picked)
{
    unsigned int bit = PassiveBit(picked);
    if (bit == 0u)
    {
        return;
    }
    player->PassiveMask |= bit;

    unsigned int mask = player->PassiveMask;

    if ((player->SynergyFlags & SYNERGY_TRIPLE_BLOOD) == 0 &&
        (mask & PassiveBit(MartyrBlood)) != 0 &&
        ((mask & PassiveBit(SadOnion)) != 0 || (mask & PassiveBit(CricketHead)) != 0))
    {
        player->SynergyFlags |= SYNERGY_TRIPLE_BLOOD;
        snprintf(effectText, sizeof(effectText), "协同激活：三向血泪！");
        effectDelay = 110;
        AudioPlaySfx(SFX_BOSS_DEFEAT);
    }

    if ((player->SynergyFlags & SYNERGY_FUNGI_OVERDRIVE) == 0 &&
        (mask & PassiveBit(LittleMushroom)) != 0 &&
        (mask & PassiveBit(MagicMushroom)) != 0)
    {
        player->SynergyFlags |= SYNERGY_FUNGI_OVERDRIVE;
        player->CanFly = true;
        player->DamageValue += 2;
        player->MoveSpeedLimit += 2;
        if (player->MoveSpeedLimit > 18) player->MoveSpeedLimit = 18;
        player->ShootRange += 15;
        snprintf(effectText, sizeof(effectText), "协同激活：菌菇过载！");
        effectDelay = 110;
        AudioPlaySfx(SFX_BOSS_DEFEAT);
    }

    if ((player->SynergyFlags & SYNERGY_DARK_PACT) == 0 &&
        (mask & PassiveBit(Mark)) != 0 &&
        (mask & PassiveBit(Pentagram)) != 0)
    {
        player->SynergyFlags |= SYNERGY_DARK_PACT;
        player->HaveBlackHeart = true;
        player->BlackHeartValue += 4;
        player->DamageValue += 3;
        player->BuffetType = BloodBuffet;
        BlackHeartBlast();
        snprintf(effectText, sizeof(effectText), "协同激活：暗影契约！");
        effectDelay = 110;
        AudioPlaySfx(SFX_BOSS_DEFEAT);
    }

    if ((player->SynergyFlags & SYNERGY_SWARM_LORD) == 0 &&
        (mask & PassiveBit(BrotherBobby)) != 0 &&
        (mask & PassiveBit(HaloOfFiles)) != 0)
    {
        player->SynergyFlags |= SYNERGY_SWARM_LORD;
        CreateHaloOfFilesEntity();
        if (player->props.tail != NULL && player->props.tail->DetailType == HaloOfFiles)
        {
            player->props.tail->angle = 180;
        }
        Entity* fam = player->props.head;
        while (fam != NULL)
        {
            if (fam->DetailType == BrotherBobby && fam->ShootSpeed > 12)
            {
                fam->ShootSpeed = fam->ShootSpeed / 2;
            }
            fam = fam->next;
        }
        snprintf(effectText, sizeof(effectText), "协同激活：虫群领主！");
        effectDelay = 110;
        AudioPlaySfx(SFX_BOSS_DEFEAT);
    }
}

void DetectPickUpProp(Entity* TargetEntity)
{
    if (TargetEntity->type != prop)return;
    if (!JudgePickUpProp(TargetEntity))return;
    if (room->type == StoreRoom && player->Money < TargetEntity->ConditionValue)return;
    switch (TargetEntity->DetailType)
    {
    case WholeHeart:
        if (player->hp == player->hp_max)return;
        player->hp += 2;
        IsLimitValue(&player->hp,player->hp_max);
        break;
    case HalfHeart:
        if (player->hp == player->hp_max)return;
        player->hp ++;
        IsLimitValue(&player->hp,player->hp_max);
        break;
    case SoulHeart:
        if (!player->HaveSoulHeart)player->HaveSoulHeart = true;
        player->SoulHeartValue += 2;
        break;
    case BlackHeart:
        if (!player->HaveBlackHeart)player->HaveBlackHeart = true;
        player->BlackHeartValue += 2;
        break;
    case coin:
        int CoinType = rand() % 10;
        if (CoinType < 7)
        {
            player->Money++;
        }else if (CoinType == 8 || CoinType == 7)
        {
            player->Money += 2;
        }else if (CoinType == 9)
        {
            player->Money += 5;
        }
        break;
    case key:
        player->KeyNumber++;
        break;
    case BombProp:
        player->BombNumber++;
        break;
    case CommonBox:
        CreateProp(rand() % (KindsOfPassivePropCommon-4),room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        break;
    case RedBox:
        int RedBoxTemp = rand() % 5;
        if (RedBoxTemp == 0 || RedBoxTemp == 1)
        {
            CreateProp(rand() % (KindsOfPropSpecial-KindsOfPassivePropCommon-1) + KindsOfPassivePropCommon+1,room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        }else if (RedBoxTemp == 2)
        {
            CreateSpider(room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE-1);
            CreateSpider(room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE+1);
            player->IsInvincible = true;
            InvincibleTime = 20;
        }else
        {
            CreateProp(rand() % (KindsOfPassivePropCommon-3),room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        }
        break;
    case GoldenBox:
        int GoldenBoxTemp = rand() % 10;
        if (GoldenBoxTemp < 7)
        {
            CreateProp(rand() % (KindsOfPropSpecial-KindsOfPassivePropCommon-1) + KindsOfPassivePropCommon+1,room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        }else if (GoldenBoxTemp == 7 || GoldenBoxTemp == 8)
        {
            CreateProp(rand() % (KindsOfCard-KindsOfPropSpecial-1) + KindsOfPropSpecial+1,room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        }else
        {
            CreateProp(rand() % (KindsOfDecoration-KindsOfCard-2) + KindsOfCard+1,room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        }
        break;
    case BrotherBobby:
        CreateBrotherBobbyEntity();
        break;
    case CricketHead:
        player->DamageValue +=1;
        snprintf(effectText, sizeof(effectText), "攻击提升！");
        effectDelay = 60;
        break;
    case WoodenSpoon:
        player->MoveSpeedLimit += 1;
        snprintf(effectText, sizeof(effectText), "移速提升！");
        effectDelay = 60;
        break;
    case HaloOfFiles:
        CreateHaloOfFilesEntity();
        break;
    case SadOnion:
        player->ShootSpeed -= 2;
        if (player->ShootSpeed < 4)player->ShootSpeed = 4;
        snprintf(effectText, sizeof(effectText), "射速提升！");
        effectDelay = 60;
        break;
    case MartyrBlood:
        player->DamageValue +=2;
        player->BuffetType = BloodBuffet;
        snprintf(effectText, sizeof(effectText), "血泪 · 攻击大增！");
        effectDelay = 60;
        break;
    case LittleMushroom:
        if (player->w == SQUARE_SIZE)
        {
            player->w = player->w*4/5;
            player->h = player->h*4/5;
        }
        player->MoveSpeedLimit += 2;
        snprintf(effectText, sizeof(effectText), "体型缩小 · 移速提升！");
        effectDelay = 60;
        break;
    case MagicMushroom:
        player->MoveSpeedLimit += 1;
        player->DamageValue +=2;
        player->hp_max += 2;
        player->hp = player->hp_max;
        snprintf(effectText, sizeof(effectText), "全属性提升！");
        effectDelay = 60;
        break;
    case Mark:
        player->HaveBlackHeart = true;
        player->BlackHeartValue += 2;
        player->DamageValue +=2;
        snprintf(effectText, sizeof(effectText), "恶魔印记 · 攻击提升！");
        effectDelay = 60;
        break;
    case Pentagram:
        player->DamageValue +=3;
        snprintf(effectText, sizeof(effectText), "五芒星 · 攻击暴涨！");
        effectDelay = 60;
        break;
    case YumHeart:
    case GuppyPaw:
    case DeathBook:
        DisplaceEntity(&room->entities,TargetEntity);
        AppendEntity(&player->props,TargetEntity);
        if (player->PlayerProp!=NULL)
        {
            player->PlayerProp->x = player->x;
            player->PlayerProp->y = player->y;
            DisplaceEntity(&player->props,player->PlayerProp);
            AppendEntity(&room->entities,player->PlayerProp);
        }
        player->PlayerProp = TargetEntity;
        player->PlayerProp->x = 0;
        player->PlayerProp->y = 0;
        break;
    case SwallowCoin:
    case BlindRage:
    case MysteriousCandy:
    case Callus:
        DisplaceEntity(&room->entities,TargetEntity);
        if (player->PlayerTrinket!=NULL)
        {
            player->PlayerTrinket->x = player->x;
            player->PlayerTrinket->y = player->y;
            AppendEntity(&room->entities,player->PlayerTrinket);
        }
        player->PlayerTrinket = TargetEntity;
        player->PlayerTrinket->x = 0;
        player->PlayerTrinket->y = 0;
        break;
    case Fool:
    case Empress:
    case Emperor:
    case Hierophant:
    case Lovers:
    case Justice:
    case Pill:
    case Cbook:
        DisplaceEntity(&room->entities,TargetEntity);
        if (player->PlayerCard!=NULL)
        {
            player->PlayerCard->x = player->x;
            player->PlayerCard->y = player->y;
            AppendEntity(&room->entities,player->PlayerCard);
        }
        player->PlayerCard = TargetEntity;
        player->PlayerCard->x = 0;
        player->PlayerCard->y = 0;
        break;
    }
    player->Money -= TargetEntity->ConditionValue;
    player->PickUpPropDelay = 40;
    AudioPlaySfx(SFX_PICKUP);
    CheckAndActivateSynergies(TargetEntity->DetailType);
    if (TargetEntity->attr == passive)
    {
        RemoveEntity(&room->entities, TargetEntity);
    }
}

void BlackHeartBlast()
{
    Entity* target = room->entities.head;
    while (target != NULL)
    {
        if (target -> type == monster)
        {
            target->hp -= 40;
        }
        target = target->next;
    }
}

void FlagCondition(Entity* prop)
{
    prop->HaveCondition = true;
    prop->Condition = coin;
    switch (prop->DetailType)
    {
    case HalfHeart:
        prop->ConditionValue = 2;
        break;
    case WholeHeart:
    case SoulHeart:
    case BombProp:
    case key:
        prop->ConditionValue = 3;
        break;
    case BrotherBobby:
    case WoodenSpoon:
        prop->ConditionValue = 6;
        break;
    case YumHeart:
    case GuppyPaw:
    case HaloOfFiles:
    case SadOnion:
    case LittleMushroom:
        prop->ConditionValue = 9;
        break;
    case DeathBook:
    case CricketHead:
    case MartyrBlood:
        prop->ConditionValue = 12;
        break;
    case Pentagram:
    case Mark:
    case MagicMushroom:
        prop->ConditionValue = 15;
        break;
    default:
        break;
    }
}

void CreateWholeHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = WholeHeart;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/WholeHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateHalfHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = HalfHeart;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/HalfHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateSoulHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = SoulHeart;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/SoulHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateBlackHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BlackHeart;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/BlackHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCoin(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = coin;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/CoinEntity.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateKey(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = key;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/KeyEntity.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateBombProp(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BombProp;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/BombProp.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCommonBox(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = CommonBox;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/CommonBox.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateRedBox(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = RedBox;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/RedBox.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateGoldenBox(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = GoldenBox;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/GoldenBox.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateYumHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = YumHeart;
    Prop->attr = active;;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop -> DelayTime = 0;
    Prop -> chargeValue = 4;
    Prop->surface = AssetLoadSurface("./external/image/YumHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateDeathBook(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = DeathBook;
    Prop->attr = active;;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop -> DelayTime = 0;
    Prop -> chargeValue = 5;
    Prop->surface = AssetLoadSurface("./external/image/DeathBook.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateBrotherBobbyProp(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BrotherBobby;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/BrotherBobby.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}



void ChargeProp()
{
    if (player->PlayerProp)
    {
        switch (DoChargeProp)
        {
        case 0:
            if (DetectExistMonster())DoChargeProp = 1;
            break;
        case 1:
            if (!DetectExistMonster())DoChargeProp = 2;
            break;
        case 2:
            player->PlayerProp->DelayTime--;
            if (player->PlayerProp->DelayTime < 0)
            {
                player->PlayerProp->DelayTime = 0;
            }
            DoChargeProp = 0;
        default:
            break;
        }
    }
}

void CreateCricketHead(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = CricketHead;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/CricketHead.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateHaloOfFilesProp(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = HaloOfFiles;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/HaloOfFiles.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateWoodenSpoon(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = WoodenSpoon;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/WoodenSpoon.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateSadOnion(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = SadOnion;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/SadOnion.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateGuppyPaw(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = GuppyPaw;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/GuppyPaw.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateMartyrBlood(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = MartyrBlood;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/MartyrBlood.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateLittleMushroom(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = LittleMushroom;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/LittleMushroom.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateMagicMushroom(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = MagicMushroom;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/MagicMushroom.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateMark(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Mark;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Mark.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreatePentagram(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Pentagram;
    Prop->attr = passive;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Pentagram.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateSwallowCoin(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = SwallowCoin;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/SwallowCoin.png");
    AppendEntity(&ROOM->entities, Prop);
}

void SwallowCoinEffect()
{
    int temp = rand() % 10;
    if (temp < 7)
    {
        player->Money++;
    }else if (temp == 7 || temp == 8)
    {
        player->Money +=2;
    }else if (temp == 9)
    {
        player->Money +=5;
    }
}

void CreateBlindRage(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BlindRage;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/BlindRage.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateMysteriousCandy(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = MysteriousCandy;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/MysteriousCandy.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCallus(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Callus;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Callus.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardFool(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Fool;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Fool.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardEmpress(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Empress;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Empress.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardEmperor(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Emperor;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Emperor.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardHierophant(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Hierophant;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Hierophant.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardLovers(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Lovers;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Lovers.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCardJustice(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Justice;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Justice.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreatePill(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Pill;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Pill.png");
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCbook(Room* ROOM,int x, int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = Cbook;
    Prop->attr = active;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = AssetLoadSurface("./external/image/Cbook.png");
    AppendEntity(&ROOM->entities, Prop);
}