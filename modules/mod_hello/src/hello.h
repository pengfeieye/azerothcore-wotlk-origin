#include "ScriptMgr.h"
#include "Chat.h"
#include "Player.h"
#include "Spell.h"

class HelloCommand : public CommandScript
{
public:
    HelloCommand() : CommandScript("HelloCommand") {}

    std::vector<Acore::ChatCommands::ChatCommandBuilder> GetCommands() const override
    {
        using namespace Acore::ChatCommands;

        static ChatCommandTable cmds =
        {
            ChatCommandBuilder("hello", HelloCommand::HandleHello, SEC_PLAYER, Console::No)
        };
        return cmds;
    }

    static bool HandleHello(ChatHandler* handler, char const* /*args*/)
    {
        handler->PSendSysMessage("这是一个gm指令!!!");
        return true;
    }
};

// 玩家脚本：在玩家登录时发送欢迎消息
class LoginWelcomeScript : public PlayerScript
{
public:
    LoginWelcomeScript() : PlayerScript("LoginWelcomeScript") {}

    void OnPlayerLogin(Player* player) override
    {
        std::string message = fmt::format("欢迎来到服务器，{}！祝你游戏愉快！", player->GetName());
        ChatHandler(player->GetSession()).PSendSysMessage(message.c_str());
    }
};

// 玩家不耗蓝
class NoManaConsumptionPlayerScript : public PlayerScript
{
public:
    NoManaConsumptionPlayerScript() : PlayerScript("NoManaConsumptionPlayerScript") {}

    // 当玩家施放技能时触发
    void OnPlayerSpellCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        // 这里我们通过判断技能消耗法力的情况，防止法力消耗
        if (player->GetPower(POWER_MANA) > 0)  // 确保玩家有法力
        {
            player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));  // 将法力恢复到最大
        }
    }

    void OnPlayerUpdate(Player* player, uint32 /*p_time*/)
    {
        // 如果技能有冷却时间，则将冷却时间设置为 0
        //const SpellInfo* spellInfo = spell->GetSpellInfo();
        //player->RemoveSpellCooldown(spellInfo->Id, true);
        //if (spellInfo && spellInfo->GetRecoveryTime() > 0)
        //{
        //    player->RemoveSpellCooldown(spellInfo->Id, true);
        //}

        // 将冷却时间减少一半
        player->RemoveAllSpellCooldown();
    }
};
