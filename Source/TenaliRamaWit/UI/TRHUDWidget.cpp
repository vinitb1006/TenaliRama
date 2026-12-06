#include "UI/TRHUDWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Styling/CoreStyle.h"

void UTRHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	BuildNativeWidgets();
	SetObjectiveText(FText::GetEmpty());
	SetPromptText(FText::GetEmpty());
	SetSubtitleText(FText::GetEmpty());
	SetWitPoints(0);
}

bool UTRHUDWidget::BuildNativeWidgets()
{
	if (WidgetTree->RootWidget)
	{
		return true;
	}

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Root;

	auto MakeText = [this, Root](const FText& Initial, FLinearColor Color, int32 FontSize)
	{
		UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>();
		Text->SetText(Initial);
		FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Bold", FontSize);
		Text->SetFont(Font);
		Text->SetColorAndOpacity(FSlateColor(Color));
		Text->SetShadowOffset(FVector2D(1.f, 1.f));
		Text->SetShadowColorAndOpacity(FLinearColor::Black);
		Root->AddChildToCanvas(Text);
		return Text;
	};

	// Quest objective - top left.
	ObjectiveLabel = MakeText(FText::GetEmpty(), FLinearColor(FColor(0xFFE9C46A)), 18);
	if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(ObjectiveLabel->Slot))
	{
		Slot->SetPosition(FVector2D(40.f, 30.f));
		Slot->SetAutoSize(true);
	}

	// Wit Points - below objective.
	WitLabel = MakeText(FText::GetEmpty(), FLinearColor(FColor(0xFF9BD1FF)), 16);
	if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(WitLabel->Slot))
	{
		Slot->SetPosition(FVector2D(40.f, 62.f));
		Slot->SetAutoSize(true);
	}

	// Subtitles - bottom center.
	SubtitleLabel = MakeText(FText::GetEmpty(), FLinearColor(FColor(0xFFFFFFFF)), 18);
	SubtitleLabel->SetAutoWrapText(true);
	SubtitleLabel->SetWrapTextAt(900.f);
	SubtitleLabel->SetHorizontalAlignment(HAlign_Center);
	if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(SubtitleLabel->Slot))
	{
		Slot->SetAnchors(FAnchors(0.f, 1.f, 1.f, 1.f));
		Slot->SetPosition(FVector2D(0.f, -220.f));
		Slot->SetAlignment(FVector2D(0.5f, 1.f));
		Slot->SetAutoSize(true);
	}

	// Interaction prompt - bottom center, below subtitles.
	PromptLabel = MakeText(FText::GetEmpty(), FLinearColor(FColor(0xFFF4D8A8)), 20);
	if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(PromptLabel->Slot))
	{
		Slot->SetAnchors(FAnchors(0.5f, 1.f, 0.5f, 1.f));
		Slot->SetPosition(FVector2D(0.f, -120.f));
		Slot->SetAlignment(FVector2D(0.5f, 1.f));
		Slot->SetAutoSize(true);
	}

	return true;
}

void UTRHUDWidget::SetObjectiveText(const FText& Text)
{
	if (ObjectiveLabel)
	{
		ObjectiveLabel->SetText(Text.IsEmpty() ? FText() : FText::Format(NSLOCTEXT("TenaliRama", "ObjectiveFmt", "◆ {0}"), Text));
	}
}

void UTRHUDWidget::SetWitPoints(int32 Points)
{
	if (WitLabel)
	{
		WitLabel->SetText(FText::Format(NSLOCTEXT("TenaliRama", "WitFmt", "Wit Points: {0}"), FText::AsNumber(Points)));
	}
}

void UTRHUDWidget::SetPromptText(const FText& Text)
{
	if (PromptLabel)
	{
		PromptLabel->SetText(Text.IsEmpty() ? FText() : FText::Format(NSLOCTEXT("TenaliRama", "PromptFmt", "[E]  {0}"), Text));
	}
}

void UTRHUDWidget::SetSubtitleText(const FText& Text)
{
	if (SubtitleLabel)
	{
		SubtitleLabel->SetText(Text);
	}
}
