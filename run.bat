IF EXIST Main.exe DEL /F Main.exe

C:\WinLibs_MinGW\bin\g++ -Wall main.cpp -o Main.exe ^
    -IC:\SFML_3.0.2_MinGW\include ^
    src/ACO_Background.cpp ^
    src/ACO_Button.cpp ^
    src/ACO_ColliderComp.cpp ^
    src/ACO_EnemyAIComp.cpp ^
    src/ACO_GameCharFactory.cpp ^
    src/ACO_GameData.cpp ^
    src/ACO_SnakeBody.cpp ^
    src/ACO_SnakeColliderComp.cpp ^
    src/ACO_SnakeHead.cpp ^
    src/ACO_SnakePool.cpp ^
    src/GD_2DBlockObject.cpp ^
    src/GD_AtlasParserM.cpp ^
    src/GD_BaseEngine.cpp ^
    src/GD_Component.cpp ^
    src/GD_GameObject.cpp ^
    src/GD_GameResource.cpp ^
    src/GD_ModularObject.cpp ^
    src/GD_Scene.cpp ^
    src/GD_ScenedGameEngine.cpp ^
    src/GD_SceneManager.cpp ^
    src/GD_TextObject.cpp ^
    src/GD_Trn.cpp ^
    src/ACO_MenuScene.cpp ^
    -LC:\SFML_3.0.2_MinGW\lib ^
    -DSFML_STATIC ^
    -lsfml-graphics-s -lsfml-window-s -lsfml-system-s ^
    -lopengl32 -lfreetype -lwinmm -lgdi32 -lsfml-main

IF EXIST Main.exe cls
IF EXIST Main.exe CALL Main.exe