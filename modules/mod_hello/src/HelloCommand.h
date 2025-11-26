#include "ScriptMgr.h"
#include "Chat.h"

class HelloCommand1 : public CommandScript
{
public:
    HelloCommand1() : CommandScript("HelloCommand") {}

    std::vector<Acore::ChatCommands::ChatCommandBuilder> GetCommands() const override
    {
        using namespace Acore::ChatCommands;

        static ChatCommandTable cmds =
        {
            ChatCommandBuilder("hello", HelloCommand1::HandleHello, SEC_PLAYER, Console::No)
        };
        return cmds;
    }

    static bool HandleHello(ChatHandler* handler, char const* /*args*/)
    {
        handler->PSendSysMessage("这是一个gm指令!!!");
        return true;
    }
};
