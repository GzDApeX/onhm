// ==== FUN_100bfbebc @ 100bfbebc ====

void FUN_100bfbebc(long param_1)

{
  cfstringStruct *pcVar1;
  ID IVar2;
  
  *(undefined1 *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_assetPreparing) = 0;
  if (*(ID *)(param_1 + 0x28) != 0) {
    IVar2 = objc_stub::copy(*(ID *)(param_1 + 0x28));
    *(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_assetDirectory) = IVar2;
    objc_stub::setText_(*(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_status),
                        &cf_Dn_h_bck_W_TR8nb_);
    objc_stub::setNeedsLayout(*(ID *)(param_1 + 0x20));
    return;
  }
  *(undefined1 *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_graphicsFailed) = 1;
  IVar2 = objc_stub::isEqualToString_(*(ID *)(param_1 + 0x30),&cf_base_resources_required);
  pcVar1 = &cfstringStruct_100f7b5c0;
  if ((int)IVar2 == 0) {
    pcVar1 = &cf_DnQY1Y_hgS_uX_Pzzbe__teW_xS0;
  }
  objc_stub::setText_(*(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_status),pcVar1)
  ;
  return;
}



