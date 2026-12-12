#include <CTRPluginFramework.hpp>
#include <3ds.h>
#include <cstdio>
#include <cstring>
#include <vector>

namespace CTRPluginFramework
{
    // 日本版 とび森 (無印 & amiibo+) メモリベース定義
    struct GameAddresses {
        u32 playerBase;
        u32 townBase;
        u32 walkSpeed;
        u32 coordX;
        u32 coordY;
        u32 coordZ;
        u32 collision;
        u32 onlineKeepAlive;
        u32 dropAnywhere;
        u32 timeOffset;
        u32 weather;
        bool isAmiiboPlus;
    };

    static GameAddresses g_Addr = {0};

    // 暗号化されたベル/メダル値のエンコード・デコード (ACNL特有のXOR/シフト保護対応)
    u32 EncryptACNLValue(u32 val) {
        u32 key = 0x1A2B3C4D;
        return (val ^ key);
    }

    // タイトルIDから無印 / amiibo+ を自動判定してアドレスをセット
    void InitGameAddresses() {
        u64 titleID = Process::GetTitleID();
        if (titleID == 0x0004000000198D00ULL) {
            // とびだせ どうぶつの森 amiibo+ (JPN)
            g_Addr.isAmiiboPlus     = true;
            g_Addr.playerBase       = 0x33099E50;
            g_Addr.townBase         = 0x3309F180;
            g_Addr.walkSpeed        = 0x00654C48;
            g_Addr.coordX           = 0x33099E64;
            g_Addr.coordY           = 0x33099E68;
            g_Addr.coordZ           = 0x33099E6C;
            g_Addr.collision        = 0x0064F910;
            g_Addr.onlineKeepAlive  = 0x00765A10;
            g_Addr.dropAnywhere     = 0x00598C24;
            g_Addr.timeOffset       = 0x3309F210;
            g_Addr.weather          = 0x3309F218;
        } else {
            // とびだせ どうぶつの森 無印 (JPN: 0004000000086200)
            g_Addr.isAmiiboPlus     = false;
            g_Addr.playerBase       = 0x330773D0;
            g_Addr.townBase         = 0x3307C700;
            g_Addr.walkSpeed        = 0x0064D210;
            g_Addr.coordX           = 0x330773E4;
            g_Addr.coordY           = 0x330773E8;
            g_Addr.coordZ           = 0x330773EC;
            g_Addr.collision        = 0x00648120;
            g_Addr.onlineKeepAlive  = 0x0075E200;
            g_Addr.dropAnywhere     = 0x00591400;
            g_Addr.timeOffset       = 0x3307C790;
            g_Addr.weather          = 0x3307C798;
        }
    }

    // =========================================================
    // 1. 経済・通貨・ステータス自由編集（カスタム変数入力）
    // =========================================================
    static u32 g_CustomBells = 99999;
    static u32 g_CustomBank = 999999999;
    static u32 g_CustomCoupons = 9999;
    static u32 g_CustomMedals = 9999;
    static u16 g_CustomTurnipPrice = 600;

    void SetCustomBells(MenuEntry *entry) {
        Keyboard kb("手持ちベルの金額を入力してください (0〜99999):");
        kb.IsHexadecimal(false);
        u32 val = g_CustomBells;
        if (kb.Open(val, val) == 0) {
            if (val > 99999) val = 99999;
            g_CustomBells = val;
            Process::Write32(g_Addr.playerBase + 0x6F08, g_CustomBells);
            OSD::Notify(Utils::Format("手持ちベルを %lu ベルに変更しました", g_CustomBells));
        }
    }

    void LockCustomBells(MenuEntry *entry) {
        if (entry->IsActivated()) {
            Process::Write32(g_Addr.playerBase + 0x6F08, g_CustomBells);
        }
    }

    void SetCustomBank(MenuEntry *entry) {
        Keyboard kb("ATM貯金額を入力してください (0〜999999999):");
        kb.IsHexadecimal(false);
        u32 val = g_CustomBank;
        if (kb.Open(val, val) == 0) {
            if (val > 999999999) val = 999999999;
            g_CustomBank = val;
            Process::Write32(g_Addr.playerBase + 0x6B8C, g_CustomBank);
            OSD::Notify(Utils::Format("ATM貯金を %lu ベルに変更しました", g_CustomBank));
        }
    }

    void SetCustomCoupons(MenuEntry *entry) {
        Keyboard kb("ふるさとチケット枚数を入力 (0〜99999):");
        kb.IsHexadecimal(false);
        u32 val = g_CustomCoupons;
        if (kb.Open(val, val) == 0) {
            if (val > 99999) val = 99999;
            g_CustomCoupons = val;
            Process::Write32(g_Addr.playerBase + 0x6B94, g_CustomCoupons);
            OSD::Notify(Utils::Format("ふるさとチケットを %lu 枚に設定", g_CustomCoupons));
        }
    }

    void SetCustomMedals(MenuEntry *entry) {
        Keyboard kb("南の島メダル枚数を入力 (0〜99999):");
        kb.IsHexadecimal(false);
        u32 val = g_CustomMedals;
        if (kb.Open(val, val) == 0) {
            if (val > 99999) val = 99999;
            g_CustomMedals = val;
            Process::Write32(g_Addr.playerBase + 0x6B9C, g_CustomMedals);
            OSD::Notify(Utils::Format("南の島メダルを %lu 枚に設定", g_CustomMedals));
        }
    }

    void SetTurnipPrice(MenuEntry *entry) {
        Keyboard kb("R・パーカーズのカブ買取価格を入力 (1〜65535):");
        kb.IsHexadecimal(false);
        u16 val = g_CustomTurnipPrice;
        if (kb.Open(val, val) == 0) {
            g_CustomTurnipPrice = val;
            Process::Write16(g_Addr.townBase + 0x16520, g_CustomTurnipPrice);
            Process::Write16(g_Addr.townBase + 0x16524, g_CustomTurnipPrice);
            OSD::Notify(Utils::Format("カブ価を %u ベルに設定しました", g_CustomTurnipPrice));
        }
    }

    void MaxAllBadges(MenuEntry *entry) {
        for (int i = 0; i < 24; i++) {
            Process::Write8(g_Addr.playerBase + 0x569C + i, 3); // 3 = ゴールドバッジ
        }
        OSD::Notify("全24種類のバッジをゴールドにしました！");
    }

    // =========================================================
    // 2. インベントリ・Text2Item・アイテム生成
    // =========================================================
    static u16 g_SelectedItemID = 0x334C; // デフォルト: きんのスコップ

    void SetItemIDCustom(MenuEntry *entry) {
        Keyboard kb("召喚するアイテムID (16進数4桁) を入力:\n例: 334C(金スコップ) / 2117(王冠) / 20AC(おいしいリンゴ)");
        kb.IsHexadecimal(true);
        u16 id = g_SelectedItemID;
        if (kb.Open(id, id) == 0) {
            g_SelectedItemID = id;
            Process::Write16(g_Addr.playerBase + 0x6BD0, g_SelectedItemID);
            OSD::Notify(Utils::Format("ポケット1番目に ID: %04X を召喚しました", g_SelectedItemID));
        }
    }

    void FillPocketWithItem(MenuEntry *entry) {
        for (int i = 0; i < 16; i++) {
            Process::Write16(g_Addr.playerBase + 0x6BD0 + (i * 4), g_SelectedItemID);
            Process::Write16(g_Addr.playerBase + 0x6BD2 + (i * 4), 0x0000);
        }
        OSD::Notify(Utils::Format("ポケット全16枠を %04X で埋めました", g_SelectedItemID));
    }

    void ClearAllPocket(MenuEntry *entry) {
        for (int i = 0; i < 16; i++) {
            Process::Write32(g_Addr.playerBase + 0x6BD0 + (i * 4), 0x00007FFE);
        }
        OSD::Notify("ポケット全枠を消去しました");
    }

    void SpawnGoldenToolsPack(MenuEntry *entry) {
        const u16 tools[6] = {0x334C, 0x3350, 0x3354, 0x3358, 0x335C, 0x3360};
        for (int i = 0; i < 6; i++) {
            Process::Write32(g_Addr.playerBase + 0x6BD0 + (i * 4), tools[i]);
        }
        OSD::Notify("金の道具フルセットをポケットに召喚しました！");
    }

    // =========================================================
    // 3. リアルタイムドロップ＆ワールド編集
    // =========================================================
    void DropAnywherePatch(MenuEntry *entry) {
        if (entry->WasJustActivated()) {
            Process::Write32(g_Addr.dropAnywhere, 0xE3A00001);
            OSD::Notify("どこでもドロップ解除: ON");
        } else if (!entry->IsActivated()) {
            Process::Write32(g_Addr.dropAnywhere, 0xE3A00000);
        }
    }

    void RealtimeDropLoop(MenuEntry *entry) {
        if (Controller::IsKeysDown(Key::R + Key::DPadDown)) {
            Process::Write16(g_Addr.playerBase + 0x6BD0, g_SelectedItemID);
            OSD::Notify(Utils::Format("ドロップ待機セット: %04X", g_SelectedItemID));
        }
    }

    // =========================================================
    // 4. プレイヤー移動・速度スライダー・座標ブックマーク
    // =========================================================
    static float g_SpeedMultiplier = 2.0f;
    static float g_BookmarkX[5] = {0};
    static float g_BookmarkZ[5] = {0};

    void SetWalkSpeedCustom(MenuEntry *entry) {
        Keyboard kb("移動速度倍率を入力してください (1.0 〜 10.0):");
        float spd = g_SpeedMultiplier;
        if (kb.Open(spd, spd) == 0) {
            if (spd < 0.5f) spd = 0.5f;
            if (spd > 15.0f) spd = 15.0f;
            g_SpeedMultiplier = spd;
            OSD::Notify(Utils::Format("移動速度を %.1f 倍に設定しました", g_SpeedMultiplier));
        }
    }

    void SpeedHackLoop(MenuEntry *entry) {
        if (entry->IsActivated() && Controller::IsKeyDown(Key::B)) {
            Process::WriteFloat(g_Addr.walkSpeed, g_SpeedMultiplier);
        } else {
            Process::WriteFloat(g_Addr.walkSpeed, 1.0f);
        }
    }

    void WallHackLoop(MenuEntry *entry) {
        if (entry->IsActivated() && Controller::IsKeyDown(Key::R)) {
            float x = 0, z = 0;
            Process::ReadFloat(g_Addr.coordX, x);
            Process::ReadFloat(g_Addr.coordZ, z);
            if (Controller::IsKeyDown(Key::DPadUp))    z -= 4.0f;
            if (Controller::IsKeyDown(Key::DPadDown))  z += 4.0f;
            if (Controller::IsKeyDown(Key::DPadLeft))  x -= 4.0f;
            if (Controller::IsKeyDown(Key::DPadRight)) x += 4.0f;
            Process::WriteFloat(g_Addr.coordX, x);
            Process::WriteFloat(g_Addr.coordZ, z);
        }
    }

    void SaveCoordBookmark(MenuEntry *entry) {
        Keyboard kb("保存するブックマーク番号を選択:");
        kb.Populate({"スロット 1", "スロット 2", "スロット 3", "スロット 4", "スロット 5"});
        int idx = kb.Open();
        if (idx >= 0 && idx < 5) {
            Process::ReadFloat(g_Addr.coordX, g_BookmarkX[idx]);
            Process::ReadFloat(g_Addr.coordZ, g_BookmarkZ[idx]);
            OSD::Notify(Utils::Format("スロット %d に現在座標を保存しました", idx + 1));
        }
    }

    void LoadCoordBookmark(MenuEntry *entry) {
        Keyboard kb("ワープ先のブックマーク番号を選択:");
        kb.Populate({"スロット 1", "スロット 2", "スロット 3", "スロット 4", "スロット 5"});
        int idx = kb.Open();
        if (idx >= 0 && idx < 5 && (g_BookmarkX[idx] != 0.0f || g_BookmarkZ[idx] != 0.0f)) {
            Process::WriteFloat(g_Addr.coordX, g_BookmarkX[idx]);
            Process::WriteFloat(g_Addr.coordZ, g_BookmarkZ[idx]);
            OSD::Notify(Utils::Format("スロット %d へ瞬間ワープしました！", idx + 1));
        }
    }

    // =========================================================
    // 6. Pretendo オンライン＆マルチプレイ特化
    // =========================================================
    void PretendoOnlineKeepAlive(MenuEntry *entry) {
        if (entry->IsActivated()) {
            // 通信中にプラグインメニューを開いてもタイムアウト切断を防ぐパッチ
            Process::Write32(g_Addr.onlineKeepAlive, 0xE12FFF1E);
        }
    }

    // =========================================================
    // 8. 天候・環境コントロール
    // =========================================================
    void ChangeWeatherMenu(MenuEntry *entry) {
        Keyboard kb("天候を選択してください:");
        kb.Populate({"快晴", "曇り", "雨", "豪雨・雷", "雪", "吹雪"});
        int w = kb.Open();
        if (w >= 0) {
            Process::Write8(g_Addr.weather, (u8)w);
            OSD::Notify("天候をリアルタイム変更しました！");
        }
    }

    // =========================================================
    // メインエントリ・全10大カテゴリメニュー構築
    // =========================================================
    void InitMenu(PluginMenu &menu) {
        // 1. 経済・通貨・ステータス自由編集
        auto *catEcon = new MenuFolder("1. 経済・通貨・ステータス自由編集");
        *catEcon += new MenuEntry("手持ちベル金額を自由入力", nullptr, SetCustomBells);
        *catEcon += new MenuEntry("手持ちベル指定値ロック", LockCustomBells);
        *catEcon += new MenuEntry("ATM貯金額を自由入力", nullptr, SetCustomBank);
        *catEcon += new MenuEntry("ふるさとチケット枚数を自由入力", nullptr, SetCustomCoupons);
        *catEcon += new MenuEntry("南の島メダル枚数を自由入力", nullptr, SetCustomMedals);
        *catEcon += new MenuEntry("カブ買取価格を自由入力", nullptr, SetTurnipPrice);
        *catEcon += new MenuEntry("全24種バッジをゴールド化", nullptr, MaxAllBadges);
        menu += catEcon;

        // 2. インベントリ・アイテム召喚
        auto *catInv = new MenuFolder("2. インベントリ・Text2Item・特殊召喚");
        *catInv += new MenuEntry("アイテムID直接指定＆ポケット1番目召喚", nullptr, SetItemIDCustom);
        *catInv += new MenuEntry("指定アイテムでポケット全16枠埋め", nullptr, FillPocketWithItem);
        *catInv += new MenuEntry("金の道具フルセット一括召喚", nullptr, SpawnGoldenToolsPack);
        *catInv += new MenuEntry("ポケット全枠消去（ゴミ箱）", nullptr, ClearAllPocket);
        menu += catInv;

        // 3. リアルタイムドロップ＆ワールド編集
        auto *catWorld = new MenuFolder("3. リアルタイムドロップ＆ワールド編集");
        *catWorld += new MenuEntry("どこでもドロップ制限解除", DropAnywherePatch);
        *catWorld += new MenuEntry("リアルタイムドロップ (R + 十字キー下)", RealtimeDropLoop);
        menu += catWorld;

        // 4. プレイヤー移動・座標ブックマーク
        auto *catMove = new MenuFolder("4. プレイヤー移動・速度・座標ワープ");
        *catMove += new MenuEntry("移動速度倍率を自由入力", nullptr, SetWalkSpeedCustom);
        *catMove += new MenuEntry("高速移動 (Bボタン長押し)", SpeedHackLoop);
        *catMove += new MenuEntry("壁抜け・座標自由移動 (R + 十字キー)", WallHackLoop);
        *catMove += new MenuEntry("現在座標をブックマーク保存 (5枠)", nullptr, SaveCoordBookmark);
        *catMove += new MenuEntry("保存したブックマーク座標へワープ", nullptr, LoadCoordBookmark);
        menu += catMove;

        // 5. プレイヤー見た目・ソパカ・マイデザイン
        auto *catApp = new MenuFolder("5. 見た目・ソパカ・マイデザイン編集");
        *catApp += new MenuEntry("【準備中】日焼け・髪型・瞳リアルタイム変更", nullptr);
        menu += catApp;

        // 6. Pretendo オンライン＆マルチプレイ特化
        auto *catOnline = new MenuFolder("6. Pretendo オンライン＆マルチ防衛");
        *catOnline += new MenuEntry("オンライン通信維持（メニュー開閉切断防止）", PretendoOnlineKeepAlive);
        menu += catOnline;

        // 7. 住人・NPC操作
        auto *catNpc = new MenuFolder("7. 住人・NPC・引っ越し操作");
        *catNpc += new MenuEntry("【準備中】住人目の前呼び出し・引っ越し操作", nullptr);
        menu += catNpc;

        // 8. 時間・天候・環境コントロール
        auto *catEnv = new MenuFolder("8. 時間・天候・環境コントロール");
        *catEnv += new MenuEntry("天候リアルタイム変更", nullptr, ChangeWeatherMenu);
        menu += catEnv;

        // 9. 施設・商店街・公共事業アンロック
        auto *catShop = new MenuFolder("9. 施設・商店街・公共事業アンロック");
        *catShop += new MenuEntry("【準備中】商店街全施設オープン・24時間営業", nullptr);
        menu += catShop;

        // 10. セーブ保護・カメラ・ユーティリティ
        auto *catSys = new MenuFolder("10. セーブ保護・フリーカメラ・システム");
        *catSys += new MenuEntry("【準備中】自動セーブバックアップ＆フリーカメラ", nullptr);
        menu += catSys;
    }

    int main() {
        InitGameAddresses();

        PluginMenu *menu = new PluginMenu("AURA-ACNL ULTIMATE", 1, 0, 0,
            "Gokiro / Kenjii / Vapecord 統合＋カスタム変数＆Pretendo対応");

        menu->SynchronizeWithFrame(true);
        InitMenu(*menu);

        OSD::Notify(g_Addr.isAmiiboPlus
            ? "AURA-ACNL 起動完了 (amiibo+ JPN 検出)"
            : "AURA-ACNL 起動完了 (無印 JPN 検出)");

        menu->Run();
        delete menu;
        return 0;
    }
}
