#include "Dialogue/TRDialogueTypes.h"

const FDialogueConversation* UTRDialogueAsset::FindConversation(FName ConversationID) const
{
	for (const FDialogueConversation& Conversation : Conversations)
	{
		if (Conversation.ConversationID == ConversationID)
		{
			return &Conversation;
		}
	}
	return nullptr;
}
