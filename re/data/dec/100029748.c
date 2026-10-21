// ==== HandleGetOutwardInfo @ 100029748 ====

/* CGameSession::HandleGetOutwardInfo(INetPacket&) */

void __thiscall CGameSession::HandleGetOutwardInfo(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  long *plVar6;
  LGM *this_00;
  long lVar7;
  long *plVar8;
  long *plVar9;
  undefined8 local_88 [4];
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  ChangeOutward::LoadOWInfoFromNetpack((ChangeOutward *)&LGM::s_changeOW,param_1);
  puVar4 = PTR_s_instance_100f7db88;
  iVar5 = Game::IsInGame();
  if ((iVar5 != 0) && ((IGM::s_isChangeOWOpen & 1) == 0)) {
    IGM::s_isChangeOWOpen = 1;
    ChangeOutward::InitCurrentAndNewHeroAppear((ChangeOutward *)&LGM::s_changeOW);
    puVar3 = PTR_s_instance_100f7db80;
    puVar2 = PTR_s_instance_100f7db78;
    if (*(long *)PTR_s_instance_100f7db80 == 0) {
      lVar7 = *(long *)PTR_s_instance_100f7db78;
      if (lVar7 != 0) {
        plVar6 = *(long **)(lVar7 + 0x308);
        if (plVar6 != (long *)0x0) {
          uVar1 = *(uint *)(plVar6 + 0x84);
          iVar5 = (**(code **)(*plVar6 + 0xa0))();
          lVar7 = *(long *)puVar2;
          if (iVar5 != 0 && uVar1 < 8) {
            local_88[0] = *(undefined8 *)(lVar7 + 0x2e8);
            local_88[1] = *(undefined8 *)(lVar7 + 0x310);
            local_88[2] = *(undefined8 *)(lVar7 + 0x300);
            local_88[3] = *(undefined8 *)(lVar7 + 0x3a8);
            local_68 = *(undefined8 *)(lVar7 + 0x410);
            uStack_60 = *(undefined8 *)(lVar7 + 0x358);
            local_58 = *(undefined8 *)(lVar7 + 0x428);
            uStack_50 = *(undefined8 *)(lVar7 + 0x598);
            plVar6 = (long *)local_88[uVar1];
            if ((plVar6 != (long *)0x0) &&
               (iVar5 = (**(code **)(*plVar6 + 0xa0))(plVar6), iVar5 != 0)) {
              (**(code **)(*plVar6 + 0x88))(plVar6,0,1);
            }
            lVar7 = *(long *)puVar2;
          }
          if (lVar7 == 0) goto LAB_100029938;
        }
        plVar9 = *(long **)(lVar7 + 0x290);
        plVar8 = *(long **)(lVar7 + 0x288);
        plVar6 = *(long **)(lVar7 + 0x538);
        if ((plVar9 != (long *)0x0) && (iVar5 = (**(code **)(*plVar9 + 0xa0))(plVar9), iVar5 != 0))
        {
          (**(code **)(*plVar9 + 0x88))(plVar9,0,1);
        }
        if ((plVar8 != (long *)0x0) && (iVar5 = (**(code **)(*plVar8 + 0xa0))(plVar8), iVar5 != 0))
        {
          (**(code **)(*plVar8 + 0x88))(plVar8,0,1);
        }
        if ((plVar6 != (long *)0x0) && (iVar5 = (**(code **)(*plVar6 + 0xa0))(plVar6), iVar5 != 0))
        {
          (**(code **)(*plVar6 + 0x88))(plVar6,0,1);
        }
      }
LAB_100029938:
      plVar6 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((plVar6 != (long *)0x0) && (*(char *)((long)plVar6 + 0x94) == '\x01')) {
        (**(code **)(*plVar6 + 0xb8))(plVar6,1);
      }
      this_00 = operator_new(0x778);
      LGM::LGM(this_00);
      Game::SetLGM(*(Game **)puVar4,*(LGM **)puVar3);
      plVar6 = *(long **)(*(long *)puVar4 + 0x180);
      if (plVar6 != (long *)0x0) {
        (**(code **)(*plVar6 + 0x18))(plVar6,1);
      }
      plVar6 = *(long **)puVar3;
      (**(code **)(*plVar6 + 0x38))(plVar6,9,0);
      ChangeOutward::s_displayPlayerNbCorrect = _s_displayPlayerNb;
      _s_displayPlayerNb = 0;
      ChangeOutward::ShowPlayerPet((ChangeOutward *)&LGM::s_changeOW,false);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        SendEnterOWTracking(*(CGameSession **)PTR_s_instance_100f7da70);
        return;
      }
      goto LAB_100029a20;
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_100029a20:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
