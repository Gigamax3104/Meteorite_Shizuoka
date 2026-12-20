//伊藤より注意事項、伝達事項まとめ
/*
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//2026/12/07日~2026/12/21日

//注意系
！命中カウントとチュートリアルの隕石出現がまだです！

//注釈系
地球とタレットの距離はInitTurretPosition()の中で設定されるようになっています
move_radius_が地球とタレットの距離を決定します

//修正系
Itouが作ったcppファイルとヘッダーファイルの配置を変えました
インクルードする時は/header又は/cppを追加してください
私が作ったUIがありますが、世界観に合わなければ修正しても構いません
UIは、Tutorial::DrawUIMoveSupport()とTutorial::ShowProgress()、Tutorial::TeachMove()、Tutorial::TeachShoot()、Tutorial::TeachHit()、Tutorial::ShowMoveProgress()、Tutorial::ShowShootProgress()、Tutorial::ShowHitProgress()を修正することで変更できます
リロード時間を変えた時は、Tutorial.cpp内のconst char* TUTORIAL_MESSAGE[]内の該当の文言を変更してください

//関数呼び出し系
チュートリアルを始めるときは、InitTutorial()を呼んでください
チュートリアルの場面中はUpdateでTutorialManager()を呼んでください
移動方向を示すUIを表示させたい時は、Initの時にLoadSupportUI()を呼び、
表示する場面中は常にRender()でDrawUIMoveSupport()を呼んでください

//提案系
砲台のリロードを表示した方が良いと思いました

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//2026/11/30日
//関数を呼んで欲しい系
Turret.cppとTurret.h内に記述されているInitTurretGraphicHandleは初期化のときに呼ぶこと
Turret.cppとTurret.hに記述されているRenderTurretをレンダリングのときに呼ぶこと
Ammo.hとAmmo.cpp内に記述されている

//ファイル配置系
タレット画像はslnxがあるフォルダと同じ階層に配置すること
弾の画像もslnxがあるフォルダと同じ階層に配置すること


//修正系
Debug.hとDebug.cppの導入に失敗、それに伴う記述(GameState.cpp内のコメントアウトした部分)があるため、削除すること
上記のコメントアウトした部分は、GameState内に記述(修正部分と書く)するため、それを参照して修正してください
Turret.cpp117行目、AmmoGraphicHandleを呼んでいるが、弾が生成される度に呼ばれるので重くなる可能性あり

*/