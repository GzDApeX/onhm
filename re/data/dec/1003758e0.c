// ==== Init @ 1003758e0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageAuction::Init(gameswf::character*) */

void __thiscall CPageAuction::Init(CPageAuction *this,character *param_1)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *puVar6;
  long *plVar7;
  int *piVar8;
  matrix *this_00;
  void *pvVar9;
  character *pcVar10;
  BaseBag *pBVar11;
  long *plVar12;
  BagTab *this_01;
  int iVar13;
  CPageAuction *pCVar14;
  CPageAuction *pCVar15;
  long lVar16;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined4 uStack_1b8;
  undefined4 local_1b4;
  undefined4 uStack_1b0;
  undefined8 uStack_1ac;
  undefined4 local_1a4;
  undefined8 local_1a0;
  float local_190;
  float fStack_18c;
  float fStack_188;
  float fStack_184;
  char local_180 [256];
  long local_80;
  
  local_80 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_1 != (character *)0x0) {
    *(character **)(this + 8) = param_1;
    puVar2 = PTR_s_instance_100f7db78;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"textBidPrice",
                           param_1);
    *(undefined8 *)(this + 0x268) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textFixedPrice",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x270) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textAuctionTime",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x298) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textAuctionTimeVal",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2a0) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textAuctionItemName",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x260) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnGoldBid",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2a8) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnGoldFixed",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2b0) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnSilverBid",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2b8) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnSilverFixed",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2c0) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnAuctionTime",
                           *(character **)(this + 8));
    *(undefined8 *)(this + 0x2c8) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",
                           *(character **)(this + 0x2a8));
    *(undefined8 *)(this + 0x278) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",
                           *(character **)(this + 0x2b0));
    *(undefined8 *)(this + 0x280) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",
                           *(character **)(this + 0x2b8));
    *(undefined8 *)(this + 0x288) = uVar4;
    uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",
                           *(character **)(this + 0x2c0));
    *(undefined8 *)(this + 0x290) = uVar4;
    lVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"comboList01",
                           *(character **)(this + 8));
    *(long *)(this + 0x2d0) = lVar5;
    *(undefined1 *)(lVar5 + 0x103) = 0;
    FUN_1003761c0(this + 0x5b0,*(undefined8 *)(this + 0x2c8),*(undefined8 *)(this + 0x2a0),lVar5,0);
    puVar6 = operator_new(0x28);
    *puVar6 = &PTR_FUN_100e908c8;
    puVar6[1] = PopupComboBoxCallback;
    puVar6[2] = 0;
    puVar6[3] = this;
    *(undefined4 *)(puVar6 + 4) = 0;
    if (*(long **)(this + 0x878) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x878) + 8))();
    }
    *(undefined8 **)(this + 0x878) = puVar6;
    FUN_100376464(this + 0x5b0);
    plVar7 = (long *)MenuUI::CAuctionTimeData::GetData
                               ((CAuctionTimeData *)(this + 0x850),*(int *)(this + 0x870));
    if (plVar7 != (long *)0x0) {
      if (*(char *)((long)plVar7 + 0x17) < '\0') {
        plVar7 = (long *)*plVar7;
      }
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar2 + 8),*(undefined8 *)(this + 0x2a0),plVar7,0,0,0);
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"button01",
                             *(character **)(this + 8));
      FUN_100204834(this + 0x2d8,uVar4);
      *(undefined1 *)(*(long *)(this + 0x2e8) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x2f8) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 0;
      this[0x328] = (CPageAuction)0x1;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"button02",
                             *(character **)(this + 8));
      FUN_100204834(this + 0x340,uVar4);
      *(undefined1 *)(*(long *)(this + 0x350) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x358) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x360) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x368) + 0x103) = 0;
      this[0x390] = (CPageAuction)0x1;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"auctionItem",
                             *(character **)(this + 8));
      lVar5 = 0;
      if (*(long *)puVar2 != 0) {
        lVar5 = *(long *)puVar2 + 8;
      }
      FUN_1001b3220(this + 0x400,lVar5,uVar4);
      (**(code **)(**(long **)(this + 0x440) + 0x260))(*(long **)(this + 0x440),&local_190);
      lVar5 = *(long *)(this + 0x440);
      if (*(character **)(lVar5 + 0x78) != (character *)0x0) {
        piVar8 = *(int **)(lVar5 + 0x70);
        if ((*(byte *)(piVar8 + 1) & 1) == 0) {
          iVar13 = *piVar8;
          *piVar8 = iVar13 + -1;
          if (iVar13 + -1 == 0) {
            gameswf::free_internal(piVar8,0);
          }
          *(undefined8 *)(lVar5 + 0x70) = 0;
          *(undefined8 *)(lVar5 + 0x78) = 0;
        }
        else {
          this_00 = (matrix *)gameswf::character::get_world_matrix(*(character **)(lVar5 + 0x78));
          gameswf::matrix::transform(this_00,(rect *)&local_190);
        }
      }
      lVar5 = gameswf::character::get_world_matrix(*(character **)(this + 0x428));
      *(int *)(this + 0x478) = (int)(*(float *)(lVar5 + 8) / 20.0 + 0.5);
      lVar5 = gameswf::character::get_world_matrix(*(character **)(this + 0x428));
      iVar13 = (int)(*(float *)(lVar5 + 0x14) / 20.0 + 0.5);
      *(int *)(this + 0x47c) = iVar13;
      uVar4 = NEON_fmov(0x41a00000,4);
      iVar13 = iVar13 + (int)((fStack_184 - fStack_188) / (float)((ulong)uVar4 >> 0x20) + 0.5);
      *(ulong *)(this + 0x480) =
           CONCAT17((char)((uint)iVar13 >> 0x18),
                    CONCAT16((char)((uint)iVar13 >> 0x10),
                             CONCAT15((char)((uint)iVar13 >> 8),
                                      CONCAT14((char)iVar13,
                                               *(int *)(this + 0x478) +
                                               (int)((fStack_18c - local_190) / (float)uVar4 + 0.5))
                                     )));
      local_180[0xe8] = '\0';
      local_180[0xe9] = '\0';
      local_180[0xea] = '\0';
      local_180[0xeb] = '\0';
      local_180[0xec] = '\0';
      local_180[0xed] = '\0';
      local_180[0xee] = '\0';
      local_180[0xef] = '\0';
      local_180[0xe0] = '\0';
      local_180[0xe1] = '\0';
      local_180[0xe2] = '\0';
      local_180[0xe3] = '\0';
      local_180[0xe4] = '\0';
      local_180[0xe5] = '\0';
      local_180[0xe6] = '\0';
      local_180[0xe7] = '\0';
      local_180[0xf8] = '\0';
      local_180[0xf9] = '\0';
      local_180[0xfa] = '\0';
      local_180[0xfb] = '\0';
      local_180[0xfc] = '\0';
      local_180[0xfd] = '\0';
      local_180[0xfe] = '\0';
      local_180[0xff] = '\0';
      local_180[0xf0] = '\0';
      local_180[0xf1] = '\0';
      local_180[0xf2] = '\0';
      local_180[0xf3] = '\0';
      local_180[0xf4] = '\0';
      local_180[0xf5] = '\0';
      local_180[0xf6] = '\0';
      local_180[0xf7] = '\0';
      local_180[200] = '\0';
      local_180[0xc9] = '\0';
      local_180[0xca] = '\0';
      local_180[0xcb] = '\0';
      local_180[0xcc] = '\0';
      local_180[0xcd] = '\0';
      local_180[0xce] = '\0';
      local_180[0xcf] = '\0';
      local_180[0xc0] = '\0';
      local_180[0xc1] = '\0';
      local_180[0xc2] = '\0';
      local_180[0xc3] = '\0';
      local_180[0xc4] = '\0';
      local_180[0xc5] = '\0';
      local_180[0xc6] = '\0';
      local_180[199] = '\0';
      local_180[0xd8] = '\0';
      local_180[0xd9] = '\0';
      local_180[0xda] = '\0';
      local_180[0xdb] = '\0';
      local_180[0xdc] = '\0';
      local_180[0xdd] = '\0';
      local_180[0xde] = '\0';
      local_180[0xdf] = '\0';
      local_180[0xd0] = '\0';
      local_180[0xd1] = '\0';
      local_180[0xd2] = '\0';
      local_180[0xd3] = '\0';
      local_180[0xd4] = '\0';
      local_180[0xd5] = '\0';
      local_180[0xd6] = '\0';
      local_180[0xd7] = '\0';
      local_180[0xa8] = '\0';
      local_180[0xa9] = '\0';
      local_180[0xaa] = '\0';
      local_180[0xab] = '\0';
      local_180[0xac] = '\0';
      local_180[0xad] = '\0';
      local_180[0xae] = '\0';
      local_180[0xaf] = '\0';
      local_180[0xa0] = '\0';
      local_180[0xa1] = '\0';
      local_180[0xa2] = '\0';
      local_180[0xa3] = '\0';
      local_180[0xa4] = '\0';
      local_180[0xa5] = '\0';
      local_180[0xa6] = '\0';
      local_180[0xa7] = '\0';
      local_180[0xb8] = '\0';
      local_180[0xb9] = '\0';
      local_180[0xba] = '\0';
      local_180[0xbb] = '\0';
      local_180[0xbc] = '\0';
      local_180[0xbd] = '\0';
      local_180[0xbe] = '\0';
      local_180[0xbf] = '\0';
      local_180[0xb0] = '\0';
      local_180[0xb1] = '\0';
      local_180[0xb2] = '\0';
      local_180[0xb3] = '\0';
      local_180[0xb4] = '\0';
      local_180[0xb5] = '\0';
      local_180[0xb6] = '\0';
      local_180[0xb7] = '\0';
      local_180[0x88] = '\0';
      local_180[0x89] = '\0';
      local_180[0x8a] = '\0';
      local_180[0x8b] = '\0';
      local_180[0x8c] = '\0';
      local_180[0x8d] = '\0';
      local_180[0x8e] = '\0';
      local_180[0x8f] = '\0';
      local_180[0x80] = '\0';
      local_180[0x81] = '\0';
      local_180[0x82] = '\0';
      local_180[0x83] = '\0';
      local_180[0x84] = '\0';
      local_180[0x85] = '\0';
      local_180[0x86] = '\0';
      local_180[0x87] = '\0';
      local_180[0x98] = '\0';
      local_180[0x99] = '\0';
      local_180[0x9a] = '\0';
      local_180[0x9b] = '\0';
      local_180[0x9c] = '\0';
      local_180[0x9d] = '\0';
      local_180[0x9e] = '\0';
      local_180[0x9f] = '\0';
      local_180[0x90] = '\0';
      local_180[0x91] = '\0';
      local_180[0x92] = '\0';
      local_180[0x93] = '\0';
      local_180[0x94] = '\0';
      local_180[0x95] = '\0';
      local_180[0x96] = '\0';
      local_180[0x97] = '\0';
      local_180[0x68] = '\0';
      local_180[0x69] = '\0';
      local_180[0x6a] = '\0';
      local_180[0x6b] = '\0';
      local_180[0x6c] = '\0';
      local_180[0x6d] = '\0';
      local_180[0x6e] = '\0';
      local_180[0x6f] = '\0';
      local_180[0x60] = '\0';
      local_180[0x61] = '\0';
      local_180[0x62] = '\0';
      local_180[99] = '\0';
      local_180[100] = '\0';
      local_180[0x65] = '\0';
      local_180[0x66] = '\0';
      local_180[0x67] = '\0';
      local_180[0x78] = '\0';
      local_180[0x79] = '\0';
      local_180[0x7a] = '\0';
      local_180[0x7b] = '\0';
      local_180[0x7c] = '\0';
      local_180[0x7d] = '\0';
      local_180[0x7e] = '\0';
      local_180[0x7f] = '\0';
      local_180[0x70] = '\0';
      local_180[0x71] = '\0';
      local_180[0x72] = '\0';
      local_180[0x73] = '\0';
      local_180[0x74] = '\0';
      local_180[0x75] = '\0';
      local_180[0x76] = '\0';
      local_180[0x77] = '\0';
      local_180[0x48] = '\0';
      local_180[0x49] = '\0';
      local_180[0x4a] = '\0';
      local_180[0x4b] = '\0';
      local_180[0x4c] = '\0';
      local_180[0x4d] = '\0';
      local_180[0x4e] = '\0';
      local_180[0x4f] = '\0';
      local_180[0x40] = '\0';
      local_180[0x41] = '\0';
      local_180[0x42] = '\0';
      local_180[0x43] = '\0';
      local_180[0x44] = '\0';
      local_180[0x45] = '\0';
      local_180[0x46] = '\0';
      local_180[0x47] = '\0';
      local_180[0x58] = '\0';
      local_180[0x59] = '\0';
      local_180[0x5a] = '\0';
      local_180[0x5b] = '\0';
      local_180[0x5c] = '\0';
      local_180[0x5d] = '\0';
      local_180[0x5e] = '\0';
      local_180[0x5f] = '\0';
      local_180[0x50] = '\0';
      local_180[0x51] = '\0';
      local_180[0x52] = '\0';
      local_180[0x53] = '\0';
      local_180[0x54] = '\0';
      local_180[0x55] = '\0';
      local_180[0x56] = '\0';
      local_180[0x57] = '\0';
      local_180[0x28] = '\0';
      local_180[0x29] = '\0';
      local_180[0x2a] = '\0';
      local_180[0x2b] = '\0';
      local_180[0x2c] = '\0';
      local_180[0x2d] = '\0';
      local_180[0x2e] = '\0';
      local_180[0x2f] = '\0';
      local_180[0x20] = '\0';
      local_180[0x21] = '\0';
      local_180[0x22] = '\0';
      local_180[0x23] = '\0';
      local_180[0x24] = '\0';
      local_180[0x25] = '\0';
      local_180[0x26] = '\0';
      local_180[0x27] = '\0';
      local_180[0x38] = '\0';
      local_180[0x39] = '\0';
      local_180[0x3a] = '\0';
      local_180[0x3b] = '\0';
      local_180[0x3c] = '\0';
      local_180[0x3d] = '\0';
      local_180[0x3e] = '\0';
      local_180[0x3f] = '\0';
      local_180[0x30] = '\0';
      local_180[0x31] = '\0';
      local_180[0x32] = '\0';
      local_180[0x33] = '\0';
      local_180[0x34] = '\0';
      local_180[0x35] = '\0';
      local_180[0x36] = '\0';
      local_180[0x37] = '\0';
      local_180[8] = '\0';
      local_180[9] = '\0';
      local_180[10] = '\0';
      local_180[0xb] = '\0';
      local_180[0xc] = '\0';
      local_180[0xd] = '\0';
      local_180[0xe] = '\0';
      local_180[0xf] = '\0';
      local_180[0] = '\0';
      local_180[1] = '\0';
      local_180[2] = '\0';
      local_180[3] = '\0';
      local_180[4] = '\0';
      local_180[5] = '\0';
      local_180[6] = '\0';
      local_180[7] = '\0';
      local_180[0x18] = '\0';
      local_180[0x19] = '\0';
      local_180[0x1a] = '\0';
      local_180[0x1b] = '\0';
      local_180[0x1c] = '\0';
      local_180[0x1d] = '\0';
      local_180[0x1e] = '\0';
      local_180[0x1f] = '\0';
      local_180[0x10] = '\0';
      local_180[0x11] = '\0';
      local_180[0x12] = '\0';
      local_180[0x13] = '\0';
      local_180[0x14] = '\0';
      local_180[0x15] = '\0';
      local_180[0x16] = '\0';
      local_180[0x17] = '\0';
      pCVar15 = this + 8;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"pageleftright.text",
                             *(character **)pCVar15);
      *(undefined8 *)(this + 0x3e0) = uVar4;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnScrollLeft",
                             *(character **)pCVar15);
      *(undefined8 *)(this + 1000) = uVar4;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnScrollRight",
                             *(character **)pCVar15);
      *(undefined8 *)(this + 0x3f0) = uVar4;
      uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"groupSub.mask",
                             *(character **)pCVar15);
      *(undefined8 *)(this + 0x3f8) = uVar4;
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar2 + 8),*(undefined8 *)(this + 0x3e0),"1 / 1",
                 ram0x000100ff068c,0,0);
      pvVar9 = operator_new(0x100);
      lVar5 = *(long *)puVar2;
      uVar4 = RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),"groupSub",*(character **)pCVar15);
      FUN_100188fb4(pvVar9,lVar5 + 8,uVar4,0,0,1,1);
      *(void **)(this + 0x228) = pvVar9;
      _snprintf(local_180,0x100,"groupSub.scroll.sub%02d");
      pCVar14 = this + 8;
      pcVar10 = (character *)
                RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_180,
                               *(character **)pCVar14);
      pCVar15 = this + 0x228;
      ScrollCycle::AddElement(*(ScrollCycle **)pCVar15,pcVar10);
      _snprintf(local_180,0x100,"groupSub.scroll.sub%02d");
      pcVar10 = (character *)
                RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_180,
                               *(character **)pCVar14);
      ScrollCycle::AddElement(*(ScrollCycle **)pCVar15,pcVar10);
      _snprintf(local_180,0x100,"groupSub.scroll.sub%02d");
      pcVar10 = (character *)
                RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_180,
                               *(character **)pCVar14);
      ScrollCycle::AddElement(*(ScrollCycle **)pCVar15,pcVar10);
      ScrollCycle::AdjustElementParam(*(ScrollCycle **)pCVar15);
      ScrollCycle::SetItems(*(ScrollCycle **)pCVar15,0);
      lVar5 = 0;
      do {
        pBVar11 = operator_new(0x9e8);
        lVar16 = 0;
        if (*(long *)puVar2 != 0) {
          lVar16 = *(long *)puVar2 + 8;
        }
        BaseBag::BaseBag(pBVar11,lVar16,0,2,*(undefined8 *)(this + 0x228),
                         *(undefined8 *)(this + 1000),*(undefined8 *)(this + 0x3f0));
        *(BaseBag **)(this + lVar5 * 8 + 0x3c8) = pBVar11;
        lVar16 = lVar5 + 1;
        iVar13 = 1;
        do {
          _sprintf(local_180,"groupSub.scroll.sub%02d.item%02d");
          uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_180,
                                 *(character **)(this + 8));
          uStack_1ac = 0;
          uStack_1b0 = 0;
          uStack_1c8 = 0;
          local_1d0 = 0;
          uStack_1b8 = 0;
          local_1b4 = 0;
          uStack_1c0 = 0;
          uStack_1e8 = 0;
          local_1f0 = 0;
          uStack_1d8 = 0;
          uStack_1e0 = 0;
          uStack_208 = 0;
          local_210 = 0;
          uStack_1f8 = 0;
          uStack_200 = 0;
          local_1a0 = 0;
          local_1a4 = 0x3f800000;
          lVar1 = 0;
          if (*(long *)puVar2 != 0) {
            lVar1 = *(long *)puVar2 + 8;
          }
          FUN_1001b3220(&local_210,lVar1,uVar4);
          BaseBag::AddBagItem(*(BaseBag **)(this + lVar5 * 8 + 0x3c8),(Item_Element *)&local_210);
          iVar13 = iVar13 + 1;
        } while (iVar13 != 0x11);
        pBVar11 = *(BaseBag **)(this + lVar5 * 8 + 0x3c8);
        pcVar10 = (character *)
                  RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"pageleftright",
                                 *(character **)(this + 8));
        BaseBag::SetPageSwitcher(pBVar11,pcVar10,4,false);
        BaseBag::SetMaxSize(*(BaseBag **)(this + lVar5 * 8 + 0x3c8),0x14,-1,0);
        _sprintf(local_180,"groupSub.scroll.sub%02d");
        lVar5 = *(long *)(this + lVar5 * 8 + 0x3c8);
        uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_180,
                               *(character **)(this + 8));
        *(undefined8 *)(lVar5 + 0x270) = uVar4;
        lVar5 = lVar16;
      } while (lVar16 != 3);
      lVar16 = *(long *)(this + 0x3c8);
      *(long *)(this + 0x3c0) = lVar16;
      *(long *)(this + 0x110) = lVar16;
      puVar3 = PTR_s_instance_100f7dbe0;
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      plVar12 = operator_new(0x20);
      plVar7 = (long *)(lVar5 + 0x730);
      plVar12[2] = lVar16;
      *(undefined4 *)(plVar12 + 3) = 0;
      lVar16 = *plVar7;
      *plVar12 = lVar16;
      plVar12[1] = (long)plVar7;
      *(long **)(lVar16 + 8) = plVar12;
      *plVar7 = (long)plVar12;
      *(long *)(lVar5 + 0x740) = *(long *)(lVar5 + 0x740) + 1;
      lVar16 = *(long *)(this + 0x3d0);
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      plVar12 = operator_new(0x20);
      plVar7 = (long *)(lVar5 + 0x730);
      plVar12[2] = lVar16;
      *(undefined4 *)(plVar12 + 3) = 0;
      lVar16 = *plVar7;
      *plVar12 = lVar16;
      plVar12[1] = (long)plVar7;
      *(long **)(lVar16 + 8) = plVar12;
      *plVar7 = (long)plVar12;
      *(long *)(lVar5 + 0x740) = *(long *)(lVar5 + 0x740) + 1;
      lVar16 = *(long *)(this + 0x3d8);
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
      plVar12 = operator_new(0x20);
      plVar7 = (long *)(lVar5 + 0x730);
      plVar12[2] = lVar16;
      *(undefined4 *)(plVar12 + 3) = 0;
      lVar16 = *plVar7;
      *plVar12 = lVar16;
      plVar12[1] = (long)plVar7;
      *(long **)(lVar16 + 8) = plVar12;
      *plVar7 = (long)plVar12;
      *(long *)(lVar5 + 0x740) = *(long *)(lVar5 + 0x740) + 1;
      this_01 = operator_new(0x50);
      lVar5 = *(long *)puVar2;
      pcVar10 = (character *)
                RenderFX::Find(*(RenderFX **)(lVar5 + 0x28),"bagTab",*(character **)(this + 8));
      BagTab::BagTab(this_01,(BaseMenu *)(lVar5 + 8),pcVar10);
      *(BagTab **)(this + 0x8a8) = this_01;
      BagTab::Init(this_01);
      SetTagType(this,0);
      (**(code **)(*(long *)this + 0xd0))(this);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
