
s32 objTick(struct PropRecord *prop)
{
	Mtxf *mtxs;
	f32 temp_f14_3;
	struct coord3d RocketCurrent;
	s32 objMovedThisFrame;
	f32 temp_f20;
	f32 nextVerticalSpeed;
	struct PropRecord *sp684;
	TICKOP tickop;
	f32 previousOpenPosition; // Start-of-tick snapshot for how open a door is.

    /** 
     * Relevant only for MP. TRUE on the one pass per frame that advances this object's
	 * shared state (projectile physics, door sounds) -- things you want to calculate
     * only once per frame, not for every player per frame. Normally applies to
	 * first player in the shuffled order determined by get_player_position_in_shuffled().
     * But for an in-flight projectile it applies to the player who fired it.
	 * Code outside this guard is per-viewport render setup and runs every pass. 
     */
	bool isSimOwner;

	s32 playerCount;
	bool applyFogCull;
	struct ALSoundState *sfx_state;
	s32 projectileAlive;

    /**
     * 0 - the move was blocked by geometry
     * 1 - the move completed unobstructed
     * 2 - the move was blocked and the caller asked for embedding
     */
	s32 moveResult;

	struct coord3d sp658;
	struct coord3d sp64C;
	struct WeaponObjRecord *weaponObj;
	f32 temp_f12_5;
	struct ModelRoData_BoundingBoxRecord *projectileBBox;
	f32 sp63C;
	f32 bboxBottomOffset;
	struct coord3d previousXAxis; // snapshot of the object's local X axis before this tick's rotation
	struct coord3d collisionNormal;
	struct coord3d collisionPoint;
	s32 hitGround;
	s32 bounceCondition;
	struct Projectile *projectile;
	s32 projectileStopped;
	struct coord3d pad5F8;
	struct coord3d pad5EC;
	f32 temp_f0_13;
	s32 cctvSeesPlayer;
	f32 var_f2;
	f32 temp_f0_14;
	f32 angleDelta;
	struct coord3d bloodStainPos;
	Mtxf inverseNodeMatrix;
	Mtxf *temp_s0_10;
	f32 previousVerticalSpeed;
	struct PropRecord *playerProp2;
	f32 yawError;
	s32 var_v0_3;
	f32 var_f0_2;
	f32 m_PropGravity;
	struct coord3d sp564;
	f32 temp_f0_31;
	f32 sp550[4];
	struct ModelRoData_BoundingBoxRecord *objectBBox;
	s32 sp548;
	struct coord3d sp53C;
	struct coord3d sp530;
#if defined(VERSION_JP) || defined(VERSION_EU)
	u32 jp_stack_pad[1];
#endif
	s32 temp_v0_32;
	s32 *temp_a1_6;
	f32 angleDelta_7;
	struct coord3d *temp_s0_13;
	struct coord3d *temp_s0_14;
	f32 m_RocketGravity;
	struct PropRecord *playerProp;
	f32 xdiff;
	f32 ydiff;
	struct ModelNode **temp_v1_7;
	f32 var_f0_3;
	struct Projectile *temp_v0_40;
	waypoint *currentWaypoint;
	Mtxf *temp_s0_21;
	struct WeaponObjRecord *airborneWeapon;
	struct StandTile *sp4F0;
	f32 angleDelta_9;
	s32 var_a0_6;
	struct WeaponObjRecord * temp_v1_10;
	Mtxf *temp_s2_7;
	struct Projectile * Rocket;
	f32 sp4D8;
	f32 targetPitch;
	struct coord3d *temp_v1_11;
	f32 temp_f20_4;
	f32 temp_f0_35;
	struct coord3d playerDirVec;
	f32 horizontalDistSq;
	f32 distanceToPlayer;
	f32 horizontalDist;
	s32 AutogunSeesPlayer;
	s32 isTracking;
	s32 hasLineOfSight;
	f32 sp4A0;
	f32 playerYaw;
	f32 playerPitch;
	f32 sp494;
	struct StandTile *collisionTile;
	f32 angleDelta_6;
	f32 var_f2_7;
	f32 temp_f2_23;
	struct ObjectRecord *obj;
	f32 targetYaw;
	struct coord3d *waypointPosition;
	struct Model *model;
	f32 temp_f12;
	bool canEmbed;
	struct StandTile *currentTile;
	s32 var_a0;
	f32 sp460;
	struct StandTile *temp_s2;
	struct coord3d sp450;
	struct StandTile *nextTile;
	f32 temp_f14_2;
	struct coord3d forwardDir;
	f32 previousYaw;
	f32 sp434;
	f32 truckAngularVelocity;
	struct coord3d vec424;
	struct coord3d vec418;
	struct coord3d vec40C;
	struct coord3d vec400;
	struct ObjectRecord *temp_v0_31;
	struct CCTVRecord * bottom_pad;
	Mtxf *objectMatrix;
	Mtxf *projectileMatrix;
	u32 pad3E4[3];
	Mtxf tempMatrix2;
	u32 pad3A0;
	struct DoorRecord *sp39C;
	u32 render_pad398;
	f32 sp394;
	Mtxf *sp390;
	s32 sp38C;
	Mtxf * render_pad388;
	f32 sp384;
	f32 sp380;
	u32 tempMatrix_head[3];
	struct CCTVRecord *sp370;
	struct DoorRecord * pad36C;
	struct coord3d sp360;
	Mtxf tempMatrix;
	struct AutogunRecord * poAGun;
	struct AutogunRecord *sp318;
	struct VehichleRecord * poTruck;
	struct coord3d sp308;
	f32 sp304;
	f32 sp300;
	Mtxf *sp2FC;
	s32 sp2F8;
	struct AircraftRecord * render_pad2F4;
	u32 pad2EC[2];
	Mtxf sp2AC;
	Mtxf sp26C;
	struct TintedGlassRecord * pad268;
	f32 var_f2_6;
	struct coord3d *sp260;
	struct coord3d *sp25C;
	struct coord3d *sp258;
	struct coord3d *sp254;
	f32 sp250;
	f32 sp24C;
	f32 sp248;
	s32 var_v1_5;
	s32 truckShouldPlayEngineSound;
	Mtxf sp200;
	struct coord3d *sp1FC;
	struct PadRecord *var_v1_4;
	struct ModelFileHeader *temp_v0_29;
	s32 var_s2_6;
	ModelRenderData sp1B0;
	struct DoorRecord * pad1AC;
	Mtxf sp16C;
	struct DoorRecord * door;
	struct coord3d *sp164;
	struct coord3d *sp160;
	struct coord3d *sp15C;
	struct ModelRoData_BoundingBoxRecord *sp158;
	f32 sp154;
	bool moveOnlyIfPathClear;
	struct Model *temp_s0_6;
	f32 *temp_v0_25;
	struct coord3d *sp168;
	f32 *temp_s0_5;
	s32 sp13C;
	s32 sp138;
	struct coord3d sp12C;
	struct coord3d sp120;
	s32 sp11C;
	struct coord3d sp110;
	struct StandTile *sp10C;
	struct StandTile *sp108;
	s32 sp104;
	struct PropRecord *sp100;
	struct beam *beam;
	s32 var_s2_5;
	Mtxf spB8;
    
	obj = prop->obj;
	model = obj->model;

	objMovedThisFrame = 0;
	tickop = TICKOP_NONE;
    
    /**
     * Since objMovedThisFrame and tickop are both set to 0 right above here,
     * this condition can never be true. previousOpenPosition is unitialized so even if this did execute
     * it would subtract from garbage. But that wouldn't matter since previousOpenPosition is set 0.0f right after this anyway.
     */
	if (objMovedThisFrame > tickop)
	{
		previousOpenPosition -= (getjointsize(g_CurrentProjectileModel, dword_CODE_bss_80075B74) * 0.5f) * flt_CODE_bss_80075B88.f[0];
	}

	previousOpenPosition = 0.0f;
	playerCount = getPlayerCount();
	applyFogCull = TRUE;

	if (obj->runtime_bitflags & RUNTIMEBITFLAG_REMOVE)
	{
		objFree(obj, 0, obj->state & PROPSTATE_RESPAWN);
		return 1;
	}
	else if (obj->runtime_bitflags & RUNTIMEBITFLAG_ISRETICK)
	{
		obj->runtime_bitflags &= ~RUNTIMEBITFLAG_ISRETICK;
	}
	else if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
	{
		prop->flags &= 0xFFFD;
		obj->runtime_bitflags |= RUNTIMEBITFLAG_ISRETICK;
		return 3;
	}

	if (playerCount == 1)
	{
		isSimOwner = TRUE;
	}
	else
	{
		isSimOwner = get_player_position_in_shuffled(get_cur_playernum()) == 0;

		if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
		{
			projectile = obj->projectile;

			if (projectile->ownerprop != NULL
#if defined(VERSION_JP) || defined(VERSION_EU)
				&& getPlayerPointerIndex(projectile->ownerprop) >= 0
#endif
			)
			
            isSimOwner = projectile->ownerprop == g_CurrentPlayer->prop;
			
		}
	}

    /**
     * sp100 is a PropRecord* but is used to store a color here. It should really be two
     * separate variables, and probably was, but got merged during decompilation.
     */
#if !defined(VERSION_EU)
	sp100 = (struct PropRecord *) &obj->nextcol;
#endif
