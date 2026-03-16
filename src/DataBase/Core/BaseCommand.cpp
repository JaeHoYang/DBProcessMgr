#include "Database/Core/BaseCommand.h"

BaseCommand::BaseCommand()
{
}

BaseCommand::~BaseCommand()
{
}

void BaseCommand::SetTimeout(ATL::CDBPropSet& props, int seconds)
{
    if (seconds > 0)
    {
        props.AddProperty(DBPROP_COMMANDTIMEOUT, (long)seconds);
    }
}