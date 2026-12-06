#include "UI/TRDialogueWidget.h"
#include "UI/TRChoiceButton.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateBrush.h"

void UTRDialogueWidget::NativeConstruct()
{
	Super::NativeConstruct();
	BuildNativeWidgets();
	HideDialogue();
}

bool UTRDialogueWidget::BuildNativeWidgets()
{
	if (WidgetTree->RootWidget)
	{
		return true;
	}

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Root;

	SheetBorder = WidgetTree->ConstructWidget<UBorder>();
	FSlateBrush SheetBrush;
	SheetBrush.DrawColor = FLinearColor(FColor(20, 14, 8, 215));
	SheetBorder->SetBackground(SheetBrush);
	SheetBorder->SetPadding(FMargin(28.f, 20.f, 28.f, 24.f));
	Root->AddChildToCanvas(SheetBorder);
	if (UCanvasPanelSlot* BorderSlot = Cast<UCanvasPanelSlot>(SheetBorder->Slot))
	{
		BorderSlot->SetAnchors(FAnchors(0.5f, 1.f, 0.5f, 1.f));
		BorderSlot->SetAlignment(FVector2D(0.5f, 1.f));
		BorderSlot->SetPosition(FVector2D(0.f, -40.f));
		BorderSlot->SetSize(FVector2D(1000.f, 300.f));
	}

	UVerticalBox* Content = WidgetTree->ConstructWidget<UVerticalBox>();
	SheetBorder->SetContent(Content);

	SpeakerLabel = WidgetTree->ConstructWidget<UTextBlock>();
	FSlateFontInfo SpeakerFont = FCoreStyle::GetDefaultFontStyle("Bold", 20);
	SpeakerLabel->SetFont(SpeakerFont);
	SpeakerLabel->SetColorAndOpacity(FSlateColor(FLinearColor(FColor(0xFFF4C561))));
	Content->AddChildToVerticalBox(SpeakerLabel);

	LineLabel = WidgetTree->ConstructWidget<UTextBlock>();
	FSlateFontInfo LineFont = FCoreStyle::GetDefaultFontStyle("Regular", 17);
	LineLabel->SetFont(LineFont);
	LineLabel->SetColorAndOpacity(FSlateColor(FLinearColor(FColor(0xFFEDE3D0))));
	LineLabel->SetAutoWrapText(true);
	Content->AddChildToVerticalBox(LineLabel).SetPadding(FMargin(0.f, 8.f, 0.f, 12.f));

	ChoicesBox = WidgetTree->ConstructWidget<UVerticalBox>();
	Content->AddChildToVerticalBox(ChoicesBox);

	return true;
}

void UTRDialogueWidget::ShowNode(const FDialogueNode& Node, int32 WitPoints, const TSet<FName>& StoryFlags)
{
	if (!BuildNativeWidgets() || !SpeakerLabel || !LineLabel)
	{
		return;
	}

	SpeakerLabel->SetText(Node.SpeakerName);
	LineLabel->SetText(Node.Line);
	RebuildChoiceButtons(Node, WitPoints, StoryFlags);

	SetVisibility(ESlateVisibility::Visible);
}

void UTRDialogueWidget::HideDialogue()
{
	SetVisibility(ESlateVisibility::Collapsed);
}

void UTRDialogueWidget::RebuildChoiceButtons(const FDialogueNode& Node, int32 WitPoints, const TSet<FName>& StoryFlags)
{
	if (!ChoicesBox)
	{
		return;
	}

	ChoicesBox->ClearChildren();
	ActiveChoiceButtons.Reset();

	bool bAnyVisible = false;
	for (int32 Index = 0; Index < Node.Choices.Num(); ++Index)
	{
		const FDialogueChoice& Choice = Node.Choices[Index];

		// Wit-gated choices stay hidden until the player is clever enough.
		if (WitPoints < Choice.MinWitPoints)
		{
			continue;
		}
		if (!Choice.RequiresFlag.IsNone() && !StoryFlags.Contains(Choice.RequiresFlag))
		{
			continue;
		}
		bAnyVisible = true;

		UTRChoiceButton* ChoiceButton = WidgetTree->ConstructWidget<UTRChoiceButton>();
		FSlateBrush NormalBrush;
		NormalBrush.DrawColor = FLinearColor(FColor(48, 34, 20, 220));
		ChoiceButton->WidgetStyle.SetNormal(NormalBrush);
		FSlateBrush HoverBrush = NormalBrush;
		HoverBrush.DrawColor = FLinearColor(FColor(84, 58, 30, 240));
		ChoiceButton->WidgetStyle.SetHovered(HoverBrush);

		UTextBlock* ButtonText = WidgetTree->ConstructWidget<UTextBlock>();
		FString Label = Choice.ChoiceText.ToString();
		if (Choice.WitPoints != 0)
		{
			Label += FString::Printf(TEXT("   (%s%d Wit)"), Choice.WitPoints > 0 ? TEXT("+") : TEXT(""), Choice.WitPoints);
		}
		ButtonText->SetText(FText::FromString(Label));
		ButtonText->SetFont(FCoreStyle::GetDefaultFontStyle("Regular", 15));
		ButtonText->SetColorAndOpacity(FSlateColor(FLinearColor(FColor(0xFFF1E6CE))));
		ButtonText->SetAutoWrapText(true);
		ButtonText->SetWrapTextAt(920.f);
		ChoiceButton->AddChild(ButtonText);

		ChoicesBox->AddChildToVerticalBox(ChoiceButton).SetPadding(FMargin(0.f, 3.f));

		const int32 PickedIndex = Index;
		ChoiceButton->ChoiceIndex = PickedIndex;
		ChoiceButton->OnPicked = [this](int32 Picked)
		{
			if (OnChoicePicked)
			{
				OnChoicePicked(Picked);
			}
		};

		ActiveChoiceButtons.Add(ChoiceButton);
	}

	if (!bAnyVisible)
	{
		// Narration line with nothing to answer - Continue ends the line.
		UTRChoiceButton* ContinueButton = WidgetTree->ConstructWidget<UTRChoiceButton>();
		FSlateBrush NormalBrush;
		NormalBrush.DrawColor = FLinearColor(FColor(48, 34, 20, 220));
		ContinueButton->WidgetStyle.SetNormal(NormalBrush);

		UTextBlock* ButtonText = WidgetTree->ConstructWidget<UTextBlock>();
		ButtonText->SetText(NSLOCTEXT("TenaliRama", "Continue", "Continue..."));
		ButtonText->SetFont(FCoreStyle::GetDefaultFontStyle("Regular", 15));
		ButtonText->SetColorAndOpacity(FSlateColor(FLinearColor(FColor(0xFFF1E6CE))));
		ContinueButton->AddChild(ButtonText);

		ChoicesBox->AddChildToVerticalBox(ContinueButton).SetPadding(FMargin(0.f, 3.f));
		ContinueButton->ChoiceIndex = -1;
		ContinueButton->OnPicked = [this](int32 Picked)
		{
			if (OnChoicePicked)
			{
				OnChoicePicked(Picked);
			}
		};
	}
}
