#include "ScriptMgr.h"
#include "Chat.h"
#include "Player.h"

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
    LoginWelcomeScript() : PlayerScript("PlayerLoginScript") {}

    void OnPlayerLogin(Player* player) override
    {
        std::string message = fmt::format("欢迎来到服务器，{}！祝你游戏愉快！", player->GetName());
        ChatHandler(player->GetSession()).PSendSysMessage(message.c_str());
    }
};
