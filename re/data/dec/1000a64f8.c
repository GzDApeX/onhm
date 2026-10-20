// ==== GenerateGles20Mask @ 1000a64f8 ====

/* STerrainTile::GenerateGles20Mask(int) */

void STerrainTile::GenerateGles20Mask(int param_1)

{
  uint uVar1;
  int iVar2;
  long *plVar3;
  undefined *puVar4;
  ulong uVar5;
  long lVar6;
  undefined8 in_x6;
  undefined8 in_x7;
  uint uVar7;
  long *plVar8;
  long lVar9;
  void *pvVar10;
  long *plVar11;
  ulong uVar12;
  ulong uVar13;
  long *local_158;
  long *local_150;
  char acStack_148 [256];
  long local_48;
  
  puVar4 = PTR_s_instance_100f7db88;
  uVar5 = (ulong)(uint)param_1;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(uVar5 + 0x70) != 0) {
    lVar6 = Application::GetIrrDevice(*(Application **)PTR_s_instance_100f7db88);
    plVar8 = *(long **)(lVar6 + 0x20);
    uVar12 = (ulong)*(uint *)(uVar5 + 0x20);
    uVar13 = (ulong)*(uint *)(uVar5 + 0x24);
    _sprintf(acStack_148,"%04d_%04d_mask");
    pvVar10 = *(void **)(uVar5 + 0xa0);
    if (pvVar10 == (void *)0x0) {
      pvVar10 = operator_new__(0xc000);
      *(void **)(uVar5 + 0xa0) = pvVar10;
      _bzero(pvVar10,0xc000);
    }
    local_158 = (long *)&DAT_8000000080;
    glitch::video::CTextureManager::createImageFromData
              (&local_150,plVar8[0x29],10,&local_158,pvVar10,0,1,in_x6,in_x7,uVar12,uVar13);
    (**(code **)(*plVar8 + 0x140))(plVar8,0x10,0);
    glitch::video::CTextureManager::addTexture(&local_158,plVar8[0x29],acStack_148,&local_150,0,0);
    if (local_158 != (long *)0x0) {
      *(int *)(local_158 + 1) = (int)local_158[1] + 1;
    }
    plVar11 = *(long **)(uVar5 + 0xf0);
    *(long **)(uVar5 + 0xf0) = local_158;
    plVar3 = local_158;
    if ((plVar11 != (long *)0x0) &&
       (iVar2 = (int)plVar11[1] + -1, *(int *)(plVar11 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*plVar11 + 0x10))(plVar11);
      (**(code **)(*plVar11 + 8))(plVar11);
      plVar3 = local_158;
    }
    local_158 = plVar3;
    if ((plVar3 != (long *)0x0) &&
       (iVar2 = (int)plVar3[1] + -1, *(int *)(plVar3 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*plVar3 + 0x10))(plVar3);
      (**(code **)(*plVar3 + 8))(plVar3);
    }
    lVar6 = *(long *)(uVar5 + 0xf0);
    if (lVar6 != 0) {
      uVar7 = *(uint *)(lVar6 + 0x50);
      if ((uVar7 & 0x1c0000) != 0x80000) {
        uVar7 = uVar7 & 0xffe3ffff | 0x80000;
        *(uint *)(lVar6 + 0x50) = uVar7;
        *(ushort *)(lVar6 + 0x58) = *(ushort *)(lVar6 + 0x58) | 0x10;
      }
      if ((uVar7 & 0xe00000) != 0x400000) {
        *(uint *)(lVar6 + 0x50) = uVar7 & 0xff1fffff | 0x400000;
        *(ushort *)(lVar6 + 0x58) = *(ushort *)(lVar6 + 0x58) | 0x20;
      }
    }
    (**(code **)(*plVar8 + 0x140))(plVar8,0x10,1);
    plVar8 = local_150;
    local_150 = (long *)0x0;
    if ((plVar8 != (long *)0x0) &&
       (iVar2 = (int)plVar8[1] + -1, *(int *)(plVar8 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*plVar8 + 0x10))(plVar8);
      (**(code **)(*plVar8 + 8))(plVar8);
    }
    if (*(void **)(uVar5 + 0xa0) != (void *)0x0) {
      operator_delete__(*(void **)(uVar5 + 0xa0));
      *(undefined8 *)(uVar5 + 0xa0) = 0;
    }
    lVar9 = *(long *)(*(long *)puVar4 + 0x158);
    uVar7 = 1;
    lVar6 = 0x88;
    do {
      glitch::video::detail::
      IMaterialParameters<glitch::video::CMaterial,glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>>
      ::setParameter<boost::intrusive_ptr<glitch::video::ITexture>>
                ((ushort)*(undefined8 *)(*(long *)(uVar5 + 0x70) + lVar6),
                 (uint)STerrainChunk::s_materialMaskId,(intrusive_ptr *)0x0);
      plVar8 = local_150;
      uVar1 = uVar7 >> (ulong)((*(uint *)(lVar9 + 0x80) & 0xf) << 1);
      uVar7 = uVar7 + 1;
      lVar6 = lVar6 + 0xa8;
    } while (uVar1 == 0);
    if ((local_150 != (long *)0x0) &&
       (iVar2 = (int)local_150[1] + -1, *(int *)(local_150 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*local_150 + 0x10))(local_150);
      (**(code **)(*plVar8 + 8))(plVar8);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
