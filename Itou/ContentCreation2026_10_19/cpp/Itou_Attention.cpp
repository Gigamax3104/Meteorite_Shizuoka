//伊藤より注意事項、伝達事項まとめ
/*
//関数を呼んで欲しい系
Turret.cppとTurret.h内に記述されているInitTurretGraphicHandleは初期化のときに呼ぶこと
Turret.cppとTurret.hに記述されているRenderTurretをレンダリングのときに呼ぶこと
Ammo.hとAmmo.cpp内に記述されている

3

3
3
[

//ファイル配置系
タレット画像はslnxがあるフォルダと同じ階層に配置すること
弾の画像もslnxがあるフォルダと同じ階層に配置すること

//修正系
Debug.hとDebug.cppの導入に失敗、それに伴う記述(GameState.cpp内のコメントアウトした部分)があるため、削除すること
上記のコメントアウトした部分は、GameState内に記述(修正部分と書く)するため、それを参照して修正してください
Turret.cpp117行目、AmmoGraphicHandleを呼んでいるが、弾が生成される度に呼ばれるので重くなる可能性あり

*/