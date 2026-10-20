// ==== LoadMSK @ 1000a59f4 ====

/* STerrainTile::LoadMSK(int, char*, char const*, int) */

void __thiscall
STerrainTile::LoadMSK(STerrainTile *this,int param_1,char *param_2,char *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  void *pvVar6;
  uint uVar7;
  ulong uVar8;
  long *plVar9;
  long lVar10;
  long *plVar11;
  undefined1 *local_168;
  long *local_160;
  long *local_158 [32];
  long local_58;
  
  puVar3 = PTR_s_instance_100f7db88;
  uVar4 = 0;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((uint)param_1 < 2) && (param_4 == 0x80)) {
    if ((param_2 != (char *)0x0) && (*(long *)(this + 0x70) != 0)) {
      lVar5 = Application::GetIrrDevice(*(Application **)PTR_s_instance_100f7db88);
      plVar9 = *(long **)(lVar5 + 0x20);
      local_160 = (long *)0x0;
      if (TerrainTiled::s_isGles1 == '\x01') {
        local_168 = &DAT_8000000080;
        glitch::video::CTextureManager::createImageFromData
                  (local_158,plVar9[0x29],2,&local_168,param_2,0,1);
        plVar11 = local_160;
        if (local_158[0] != (long *)0x0) {
          *(int *)(local_158[0] + 1) = (int)local_158[0][1] + 1;
        }
        local_160 = local_158[0];
        if ((plVar11 != (long *)0x0) &&
           (iVar2 = (int)plVar11[1] + -1, *(int *)(plVar11 + 1) = iVar2, iVar2 == 0)) {
          (**(code **)(*plVar11 + 0x10))(plVar11);
          (**(code **)(*plVar11 + 8))(plVar11);
        }
        plVar11 = local_158[0];
        if ((local_158[0] != (long *)0x0) &&
           (iVar2 = (int)local_158[0][1] + -1, *(int *)(local_158[0] + 1) = iVar2, iVar2 == 0)) {
          (**(code **)(*local_158[0] + 0x10))(local_158[0]);
          (**(code **)(*plVar11 + 8))(plVar11);
        }
        (**(code **)(*plVar9 + 0x140))(plVar9,0x10,0);
        glitch::video::CTextureManager::addTexture(local_158,plVar9[0x29],param_3,&local_160,0,0);
        if (local_158[0] != (long *)0x0) {
          *(int *)(local_158[0] + 1) = (int)local_158[0][1] + 1;
        }
        plVar11 = *(long **)(this + (ulong)(uint)param_1 * 8 + 0x100);
        *(long **)(this + (ulong)(uint)param_1 * 8 + 0x100) = local_158[0];
        if ((plVar11 != (long *)0x0) &&
           (iVar2 = (int)plVar11[1] + -1, *(int *)(plVar11 + 1) = iVar2, iVar2 == 0)) {
          (**(code **)(*plVar11 + 0x10))(plVar11);
          (**(code **)(*plVar11 + 8))(plVar11);
        }
        if ((local_158[0] != (long *)0x0) &&
           (iVar2 = (int)local_158[0][1] + -1, *(int *)(local_158[0] + 1) = iVar2, iVar2 == 0)) {
          (**(code **)(*local_158[0] + 0x10))(local_158[0]);
          (**(code **)(*local_158[0] + 8))(local_158[0]);
        }
        lVar5 = *(long *)(this + (ulong)(uint)param_1 * 8 + 0x100);
        if (lVar5 != 0) {
          uVar7 = *(uint *)(lVar5 + 0x50);
          if ((uVar7 & 0x1c0000) != 0x80000) {
            uVar7 = uVar7 & 0xffe3ffff | 0x80000;
            *(uint *)(lVar5 + 0x50) = uVar7;
            *(ushort *)(lVar5 + 0x58) = *(ushort *)(lVar5 + 0x58) | 0x10;
          }
          if ((uVar7 & 0xe00000) != 0x400000) {
            *(uint *)(lVar5 + 0x50) = uVar7 & 0xff1fffff | 0x400000;
            *(ushort *)(lVar5 + 0x58) = *(ushort *)(lVar5 + 0x58) | 0x20;
          }
        }
        (**(code **)(*plVar9 + 0x140))(plVar9,0x10,1);
        plVar9 = local_160;
        local_160 = (long *)0x0;
        if ((plVar9 != (long *)0x0) &&
           (iVar2 = (int)plVar9[1] + -1, *(int *)(plVar9 + 1) = iVar2, iVar2 == 0)) {
          (**(code **)(*plVar9 + 0x10))(plVar9);
          (**(code **)(*plVar9 + 8))(plVar9);
        }
        lVar10 = *(long *)(*(long *)puVar3 + 0x158);
        lVar5 = (ulong)(param_1 + 1) * 8 + 0x70;
        uVar7 = 1;
        do {
          glitch::video::detail::
          IMaterialParameters<glitch::video::CMaterial,glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>>
          ::setParameter<boost::intrusive_ptr<glitch::video::ITexture>>
                    ((ushort)*(undefined8 *)(*(long *)(this + 0x70) + lVar5),
                     (uint)(ushort)(&STerrainChunk::s_materialMaskId)[(uint)param_1],
                     (intrusive_ptr *)0x0);
          uVar1 = uVar7 >> (ulong)((*(uint *)(lVar10 + 0x80) & 0xf) << 1);
          uVar7 = uVar7 + 1;
          lVar5 = lVar5 + 0xa8;
        } while (uVar1 == 0);
      }
      else {
        if (*(long *)(this + 0xa0) == 0) {
          pvVar6 = operator_new__(0xc000);
          *(void **)(this + 0xa0) = pvVar6;
          _bzero(pvVar6,0xc000);
        }
        lVar5 = 0;
        uVar8 = (ulong)(uint)param_1;
        do {
          *(char *)(*(long *)(this + 0xa0) + uVar8) = param_2[lVar5];
          lVar5 = lVar5 + 1;
          uVar8 = uVar8 + 3;
        } while (lVar5 != 0x4000);
        _sprintf((char *)local_158,"%04d_%04d_mask");
      }
      plVar9 = local_160;
      uVar7 = 2;
      if (param_1 != 0) {
        uVar7 = 4;
      }
      *(uint *)(this + 0x144) = *(uint *)(this + 0x144) | uVar7;
      if ((local_160 != (long *)0x0) &&
         (iVar2 = (int)local_160[1] + -1, *(int *)(local_160 + 1) = iVar2, iVar2 == 0)) {
        (**(code **)(*local_160 + 0x10))(local_160);
        (**(code **)(*plVar9 + 8))(plVar9);
      }
    }
    uVar4 = 0x80;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar4);
  }
  return;
}
