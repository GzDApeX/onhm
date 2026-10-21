// ==== GetHeadIconName @ 100104148 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Creature::GetHeadIconName(char*) */

void __thiscall Creature::GetHeadIconName(Creature *this,char *param_1)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  uint uVar5;
  int iVar6;
  undefined8 *puVar7;
  ulong uVar8;
  char *pcVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  
  iVar6 = (**(code **)(*(long *)this + 0x310))();
  if (iVar6 != 0) {
    iVar6 = (**(code **)(*(long *)this + 0x310))(this);
    if (iVar6 < 5) {
      if (iVar6 == 1) {
        pcVar9 = "ui/icons/head/ui_head_questlowLevel.png";
      }
      else {
        if (iVar6 != 3) {
          if (iVar6 == 4) {
            pcVar9 = "ui/icons/head/ui_head_questavailable_special.png";
            goto LAB_100104278;
          }
          goto LAB_1001042b0;
        }
        pcVar9 = "ui/icons/head/ui_head_questunfinished.png";
      }
      uVar10 = *(undefined8 *)pcVar9;
      uVar12 = *(undefined8 *)(pcVar9 + 0x18);
      uVar11 = *(undefined8 *)(pcVar9 + 0x10);
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(pcVar9 + 8);
      *(undefined8 *)param_1 = uVar10;
      *(undefined8 *)(param_1 + 0x18) = uVar12;
      *(undefined8 *)(param_1 + 0x10) = uVar11;
      uVar10 = *(undefined8 *)(pcVar9 + 0x20);
      *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(pcVar9 + 0x28);
      *(undefined8 *)(param_1 + 0x20) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x30);
      *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(pcVar9 + 0x38);
      *(undefined8 *)(param_1 + 0x30) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x70);
      *(undefined8 *)(param_1 + 0x78) = *(undefined8 *)(pcVar9 + 0x78);
      *(undefined8 *)(param_1 + 0x70) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x60);
      *(undefined8 *)(param_1 + 0x68) = *(undefined8 *)(pcVar9 + 0x68);
      *(undefined8 *)(param_1 + 0x60) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x50);
      *(undefined8 *)(param_1 + 0x58) = *(undefined8 *)(pcVar9 + 0x58);
      *(undefined8 *)(param_1 + 0x50) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x40);
      *(undefined8 *)(param_1 + 0x48) = *(undefined8 *)(pcVar9 + 0x48);
      *(undefined8 *)(param_1 + 0x40) = uVar10;
      uVar10 = ram0x000100c9553d;
      if ((((byte)this[0xb8] >> 1 & 1) != 0) || (((byte)this[0x630] & 1) == 0)) goto LAB_1001042b0;
      pcVar9 = "ui/icons/head/ui_head_chat.png";
      *(undefined8 *)(param_1 + 0x48) = s_ui_icons_head_ui_head_book_monk__100c95542._3_8_;
      *(undefined8 *)(param_1 + 0x40) = uVar10;
      uVar10 = s_ui_icons_head_ui_head_book_monk__100c95542._11_8_;
      *(undefined8 *)(param_1 + 0x58) = s_ui_icons_head_ui_head_book_monk__100c95542._19_8_;
      *(undefined8 *)(param_1 + 0x50) = uVar10;
      uVar10 = s_ui_icons_head_ui_head_book_monk__100c95542._27_8_;
      *(undefined8 *)(param_1 + 0x68) = ram0x000100c95565;
      *(undefined8 *)(param_1 + 0x60) = uVar10;
      uVar10 = s_ui_icons_head_ui_head_book_mage__100c95566._7_8_;
      *(undefined8 *)(param_1 + 0x78) = s_ui_icons_head_ui_head_book_mage__100c95566._15_8_;
      *(undefined8 *)(param_1 + 0x70) = uVar10;
      uVar10 = s_ui_icons_head_ui_head_chat_png_100c954fd._0_8_;
      *(undefined8 *)(param_1 + 8) = s_ui_icons_head_ui_head_chat_png_100c954fd._8_8_;
      *(undefined8 *)param_1 = uVar10;
      uVar10 = s_ui_icons_head_ui_head_chat_png_100c954fd._16_8_;
      *(undefined8 *)(param_1 + 0x18) = ram0x000100c95515;
      *(undefined8 *)(param_1 + 0x10) = uVar10;
    }
    else {
      if (iVar6 == 5) {
        pcVar9 = "ui/icons/head/ui_head_questavailable.png";
      }
      else if (iVar6 == 6) {
        pcVar9 = "ui/icons/head/ui_head_questfinished_special.png";
      }
      else {
        if (iVar6 != 7) goto LAB_1001042b0;
        pcVar9 = "ui/icons/head/ui_head_questfinished.png";
      }
LAB_100104278:
      uVar10 = *(undefined8 *)(pcVar9 + 0x40);
      *(undefined8 *)(param_1 + 0x48) = *(undefined8 *)(pcVar9 + 0x48);
      *(undefined8 *)(param_1 + 0x40) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x50);
      *(undefined8 *)(param_1 + 0x58) = *(undefined8 *)(pcVar9 + 0x58);
      *(undefined8 *)(param_1 + 0x50) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x60);
      *(undefined8 *)(param_1 + 0x68) = *(undefined8 *)(pcVar9 + 0x68);
      *(undefined8 *)(param_1 + 0x60) = uVar10;
      uVar10 = *(undefined8 *)(pcVar9 + 0x70);
      *(undefined8 *)(param_1 + 0x78) = *(undefined8 *)(pcVar9 + 0x78);
      *(undefined8 *)(param_1 + 0x70) = uVar10;
      uVar10 = *(undefined8 *)pcVar9;
      uVar12 = *(undefined8 *)(pcVar9 + 0x18);
      uVar11 = *(undefined8 *)(pcVar9 + 0x10);
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(pcVar9 + 8);
      *(undefined8 *)param_1 = uVar10;
      *(undefined8 *)(param_1 + 0x18) = uVar12;
      *(undefined8 *)(param_1 + 0x10) = uVar11;
    }
    uVar10 = *(undefined8 *)(pcVar9 + 0x20);
    *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(pcVar9 + 0x28);
    *(undefined8 *)(param_1 + 0x20) = uVar10;
    uVar10 = *(undefined8 *)(pcVar9 + 0x30);
    *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(pcVar9 + 0x38);
    *(undefined8 *)(param_1 + 0x30) = uVar10;
  }
LAB_1001042b0:
  if (*param_1 != '\0') {
    return;
  }
  uVar5 = *(uint *)(this + 0x630);
  if ((uVar5 & 0x3c000000) != 0) {
    lVar1 = 0;
    if ((uVar5 & 0x4000000) != 0) {
      lVar1 = 3;
    }
    lVar2 = 2;
    if ((uVar5 & 0x8000000) == 0) {
      lVar2 = lVar1;
    }
    lVar1 = 1;
    if ((uVar5 & 0x10000000) == 0) {
      lVar1 = lVar2;
    }
    lVar2 = 0;
    if ((uVar5 & 0x20000000) == 0) {
      lVar2 = lVar1;
    }
    puVar7 = (undefined8 *)(&PTR_s_ui_icons_head_ui_head_book_range_100e76cd0)[lVar2];
    uVar10 = puVar7[4];
    uVar12 = puVar7[7];
    uVar11 = puVar7[6];
    uVar16 = puVar7[1];
    uVar15 = *puVar7;
    uVar14 = puVar7[3];
    uVar13 = puVar7[2];
    *(undefined8 *)(param_1 + 0x28) = puVar7[5];
    *(undefined8 *)(param_1 + 0x20) = uVar10;
    *(undefined8 *)(param_1 + 0x38) = uVar12;
    *(undefined8 *)(param_1 + 0x30) = uVar11;
    *(undefined8 *)(param_1 + 8) = uVar16;
    *(undefined8 *)param_1 = uVar15;
    *(undefined8 *)(param_1 + 0x18) = uVar14;
    *(undefined8 *)(param_1 + 0x10) = uVar13;
    uVar11 = puVar7[9];
    uVar10 = puVar7[8];
    uVar13 = puVar7[0xb];
    uVar12 = puVar7[10];
    uVar14 = puVar7[0xc];
    uVar16 = puVar7[0xf];
    uVar15 = puVar7[0xe];
    *(undefined8 *)(param_1 + 0x68) = puVar7[0xd];
    *(undefined8 *)(param_1 + 0x60) = uVar14;
    *(undefined8 *)(param_1 + 0x78) = uVar16;
    *(undefined8 *)(param_1 + 0x70) = uVar15;
    *(undefined8 *)(param_1 + 0x48) = uVar11;
    *(undefined8 *)(param_1 + 0x40) = uVar10;
    *(undefined8 *)(param_1 + 0x58) = uVar13;
    *(undefined8 *)(param_1 + 0x50) = uVar12;
    if (*param_1 != '\0') {
      return;
    }
  }
  if (*(int *)(this + 0x760) == 0x7d364) {
    pcVar9 = "ui/icons/head/ui_head_vip_gifts_01.png";
  }
  else {
    uVar5 = *(uint *)(this + 0x630);
    if (((uVar5 >> 2 & 1) != 0) && (((byte)this[0x827] >> 6 & 1) == 0)) {
      if ((uVar5 >> 0x18 & 1) == 0) {
        if ((uVar5 >> 0x16 & 1) == 0) {
          if ((uVar5 >> 0x13 & 1) == 0) {
            if ((int)uVar5 < 0) {
              uVar8 = 0xb;
            }
            else if ((uVar5 >> 0x10 & 1) == 0) {
              if ((uVar5 >> 0xf & 1) == 0) {
                if ((uVar5 >> 0xb & 1) == 0) {
                  uVar8 = 2;
                  if ((uVar5 & 0x20) == 0) {
                    uVar8 = (ulong)(uVar5 >> 4) & 1;
                  }
                  uVar3 = 3;
                  if ((uVar5 & 0x40) == 0) {
                    uVar3 = uVar8;
                  }
                  uVar8 = 4;
                  if ((uVar5 & 0x80) == 0) {
                    uVar8 = uVar3;
                  }
                  uVar3 = 5;
                  if ((uVar5 & 0x100) == 0) {
                    uVar3 = uVar8;
                  }
                  uVar4 = 6;
                  if ((uVar5 & 0x200) == 0) {
                    uVar4 = uVar3;
                  }
                  uVar8 = 7;
                  if ((uVar5 & 0x400) == 0) {
                    uVar8 = uVar4;
                  }
                }
                else {
                  uVar8 = 8;
                }
              }
              else {
                uVar8 = 9;
              }
            }
            else {
              uVar8 = 10;
            }
          }
          else {
            uVar8 = 0xc;
          }
        }
        else {
          uVar8 = 0xd;
        }
      }
      else {
        uVar8 = 0xe;
      }
      puVar7 = (undefined8 *)(&PTR_s_ui_icons_head_ui_head_food_png_100e76cf0)[uVar8];
      uVar10 = puVar7[4];
      uVar12 = puVar7[7];
      uVar11 = puVar7[6];
      uVar16 = puVar7[1];
      uVar15 = *puVar7;
      uVar14 = puVar7[3];
      uVar13 = puVar7[2];
      *(undefined8 *)(param_1 + 0x28) = puVar7[5];
      *(undefined8 *)(param_1 + 0x20) = uVar10;
      *(undefined8 *)(param_1 + 0x38) = uVar12;
      *(undefined8 *)(param_1 + 0x30) = uVar11;
      *(undefined8 *)(param_1 + 8) = uVar16;
      *(undefined8 *)param_1 = uVar15;
      *(undefined8 *)(param_1 + 0x18) = uVar14;
      *(undefined8 *)(param_1 + 0x10) = uVar13;
      uVar11 = puVar7[9];
      uVar10 = puVar7[8];
      uVar13 = puVar7[0xb];
      uVar12 = puVar7[10];
      uVar14 = puVar7[0xc];
      uVar16 = puVar7[0xf];
      uVar15 = puVar7[0xe];
      *(undefined8 *)(param_1 + 0x68) = puVar7[0xd];
      *(undefined8 *)(param_1 + 0x60) = uVar14;
      *(undefined8 *)(param_1 + 0x78) = uVar16;
      *(undefined8 *)(param_1 + 0x70) = uVar15;
      *(undefined8 *)(param_1 + 0x48) = uVar11;
      *(undefined8 *)(param_1 + 0x40) = uVar10;
      *(undefined8 *)(param_1 + 0x58) = uVar13;
      *(undefined8 *)(param_1 + 0x50) = uVar12;
      if (*param_1 != '\0') {
        return;
      }
    }
    uVar10 = ram0x000100c9553d;
    uVar5 = *(uint *)(this + 0x630);
    if ((uVar5 >> 0x19 & 1) == 0) {
      if ((uVar5 >> 0x15 & 1) == 0) {
        if ((uVar5 >> 0xe & 1) == 0) {
          if ((uVar5 >> 0x12 & 1) == 0) {
            if ((uVar5 & 1) != 0) {
              if (((byte)this[0xb8] >> 1 & 1) != 0) {
                return;
              }
              pcVar9 = "ui/icons/head/ui_head_chat.png";
              *(undefined8 *)(param_1 + 0x48) = s_ui_icons_head_ui_head_book_monk__100c95542._3_8_;
              *(undefined8 *)(param_1 + 0x40) = uVar10;
              uVar10 = s_ui_icons_head_ui_head_book_monk__100c95542._11_8_;
              *(undefined8 *)(param_1 + 0x58) = s_ui_icons_head_ui_head_book_monk__100c95542._19_8_;
              *(undefined8 *)(param_1 + 0x50) = uVar10;
              uVar10 = s_ui_icons_head_ui_head_book_monk__100c95542._27_8_;
              *(undefined8 *)(param_1 + 0x68) = ram0x000100c95565;
              *(undefined8 *)(param_1 + 0x60) = uVar10;
              uVar10 = s_ui_icons_head_ui_head_book_mage__100c95566._7_8_;
              *(undefined8 *)(param_1 + 0x78) = s_ui_icons_head_ui_head_book_mage__100c95566._15_8_;
              *(undefined8 *)(param_1 + 0x70) = uVar10;
              uVar10 = s_ui_icons_head_ui_head_chat_png_100c954fd._0_8_;
              *(undefined8 *)(param_1 + 8) = s_ui_icons_head_ui_head_chat_png_100c954fd._8_8_;
              *(undefined8 *)param_1 = uVar10;
              uVar10 = s_ui_icons_head_ui_head_chat_png_100c954fd._16_8_;
              *(undefined8 *)(param_1 + 0x18) = ram0x000100c95515;
              *(undefined8 *)(param_1 + 0x10) = uVar10;
              goto LAB_100104494;
            }
            uVar5 = *(uint *)(this + 0x824);
            if ((uVar5 >> 0x19 & 1) == 0) {
              if ((uVar5 >> 0x1d & 1) == 0) {
                if ((uVar5 >> 0x1e & 1) == 0) {
                  if ((-1 < (int)uVar5) && (((byte)this[0x8b0] & 1) == 0)) {
                    return;
                  }
                  goto LAB_100104458;
                }
                pcVar9 = "ui/icons/head/ui_head_exchange.png";
              }
              else {
                pcVar9 = "ui/icons/head/ui_head_beauty.png";
              }
            }
            else {
              pcVar9 = "ui/icons/head/ui_head_namechange.png";
            }
          }
          else {
            pcVar9 = "ui/icons/head/ui_head_arena.png";
          }
        }
        else {
          pcVar9 = "ui/icons/head/ui_head_compounder.png";
        }
      }
      else {
LAB_100104458:
        pcVar9 = "ui/icons/head/ui_head_auction.png";
      }
    }
    else {
      pcVar9 = "ui/icons/head/ui_head_teleport.png";
    }
  }
  uVar10 = *(undefined8 *)(pcVar9 + 0x40);
  *(undefined8 *)(param_1 + 0x48) = *(undefined8 *)(pcVar9 + 0x48);
  *(undefined8 *)(param_1 + 0x40) = uVar10;
  uVar10 = *(undefined8 *)(pcVar9 + 0x50);
  *(undefined8 *)(param_1 + 0x58) = *(undefined8 *)(pcVar9 + 0x58);
  *(undefined8 *)(param_1 + 0x50) = uVar10;
  uVar10 = *(undefined8 *)(pcVar9 + 0x60);
  *(undefined8 *)(param_1 + 0x68) = *(undefined8 *)(pcVar9 + 0x68);
  *(undefined8 *)(param_1 + 0x60) = uVar10;
  uVar10 = *(undefined8 *)(pcVar9 + 0x70);
  *(undefined8 *)(param_1 + 0x78) = *(undefined8 *)(pcVar9 + 0x78);
  *(undefined8 *)(param_1 + 0x70) = uVar10;
  uVar10 = *(undefined8 *)pcVar9;
  uVar12 = *(undefined8 *)(pcVar9 + 0x18);
  uVar11 = *(undefined8 *)(pcVar9 + 0x10);
  *(undefined8 *)(param_1 + 8) = *(undefined8 *)(pcVar9 + 8);
  *(undefined8 *)param_1 = uVar10;
  *(undefined8 *)(param_1 + 0x18) = uVar12;
  *(undefined8 *)(param_1 + 0x10) = uVar11;
LAB_100104494:
  uVar10 = *(undefined8 *)(pcVar9 + 0x20);
  *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(pcVar9 + 0x28);
  *(undefined8 *)(param_1 + 0x20) = uVar10;
  uVar10 = *(undefined8 *)(pcVar9 + 0x30);
  *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(pcVar9 + 0x38);
  *(undefined8 *)(param_1 + 0x30) = uVar10;
  return;
}
