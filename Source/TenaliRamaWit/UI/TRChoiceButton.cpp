#include "UI/TRChoiceButton.h"

UTRChoiceButton::UTRChoiceButton()
{
}

void UTRChoiceButton::PostInitProperties()
{
	Super::PostInitProperties();
	if (!HasAnyFlags(RF_ClassDefaultObject))
	{
		OnClicked.AddDynamic(this, &UTRChoiceButton::HandleClicked);
	}
}

void UTRChoiceButton::HandleClicked()
{
	if (OnPicked)
	{
		OnPicked(ChoiceIndex);
	}
}
