#include <QApplication>
#include <QAction>
#include <QColor>
#include <QDir>
#include <QMenu>
#include <QMenuBar>
#include <QTemporaryDir>
#include "createproject.h"
#include "about.h"
#include "browsemapevents.h"
#include "configureevent_displaymessage.h"
#include "database.h"
#include "loading.h"
#include "localization.h"
#include "mainwindow.h"
#include "mapproperties.h"
#include "openproject.h"
#include "projectdata.h"
#include "variableselector.h"

static bool smokeWidget(QWidget &widget)
{
	qInfo() << "Showing" << widget.metaObject()->className();
	widget.show();
	QApplication::processEvents();
	if (!widget.isVisible() || widget.grab().isNull())
	{
		qCritical() << "Widget smoke test failed" << widget.metaObject()->className();
		return false;
	}
	qInfo() << "Closing" << widget.metaObject()->className();
	widget.close();
	QApplication::processEvents();
	qInfo() << "Closed" << widget.metaObject()->className();
	return true;
}

int main(int argc, char **argv)
{
	QApplication application(argc, argv);
	Localization::install(application);
	const QString root = qEnvironmentVariable("OPENRPGMAKER_TEST_ROOT");
	if (root.isEmpty())
		return 2;
	QTemporaryDir temporary;
	if (!temporary.isValid())
		return 2;
	ProjectData::datadir = root + QStringLiteral("/data");
	ProjectData::homePath = temporary.path();
	ProjectData::projectsdir = temporary.path() + QStringLiteral("/Projects");
	if (!QDir().mkpath(ProjectData::projectsdir))
		return 2;
	qInfo() << "Testing main window";
	{
		MainWindow window;
		ProjectData::mainwindow = &window;
		if (window.menuBar()->actions().isEmpty() || window.aNewProject == nullptr || window.aDatabase == nullptr)
			return 1;
		const bool french = Localization::language() == "fr";
		const QString projectMenu = french ? QStringLiteral("&Projet") : QStringLiteral("&Project");
		const QString newProjectAction = french ? QStringLiteral("&Nouveau projet") : QStringLiteral("&New Project");
		const QString languageMenu = french ? QStringLiteral("&Langue") : QStringLiteral("&Language");
		if (window.menu_File->title() != projectMenu || window.aNewProject->text() != newProjectAction)
			return 1;
		bool languageMenuFound = false;
		for (QAction *action : window.menuBar()->actions())
		{
			if (action->menu() != nullptr && action->menu()->title() == languageMenu)
				languageMenuFound = true;
		}
		if (!languageMenuFound)
			return 1;
		if (french)
		{
			window.show();
			QApplication::processEvents();
			if (!Localization::setLanguage(application, QStringLiteral("en")))
				return 1;
			QApplication::processEvents();
			if (window.menu_File->title() != QStringLiteral("&Project"))
				return 1;
			if (!Localization::setLanguage(application, QStringLiteral("fr")))
				return 1;
			QApplication::processEvents();
			if (window.menu_File->title() != QStringLiteral("&Projet"))
				return 1;
		}
		if (!smokeWidget(window))
			return 1;
	}
	ProjectData::mainwindow = nullptr;
	ProjectData::resizeNumberVariables(100);
	ProjectData::resizeStringVariables(100);
	ProjectData::resizeSwitchVariables(100);
	qInfo() << "Testing about dialog";
	{
		About dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("À propos") : QStringLiteral("About");
		if (dialog.windowTitle() != expectedTitle)
			return 1;
		if (french)
		{
			if (!dialog.label_2->text().contains(QStringLiteral("est un outil utilisé pour"))
				|| !dialog.label_5->text().contains(QStringLiteral("Visitez le"))
				|| !dialog.label_5->text().contains(QStringLiteral("http://openrpgmaker.sourceforge.net")))
				return 1;
		}
		else if (!dialog.label_2->text().contains(QStringLiteral("is a tool used to")))
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing database";
	{
		Database dialog;
		const bool french = Localization::language() == "fr";
		const QString databaseTitle = french ? QStringLiteral("Base de données") : QStringLiteral("Database");
		const QString tilesetsButton = french ? QStringLiteral("Jeux de tuiles") : QStringLiteral("Tilesets");
		const QString tilesetsTab = french ? QStringLiteral("Jeux de tuiles") : QStringLiteral("Tilesets");
		const QString charactersTab = french ? QStringLiteral("Onglet Personnage") : QStringLiteral("Character Tab");
		const QString characterSpritesTab = french ? QStringLiteral("Onglet Personnages de combat") : QStringLiteral("Battle Characters Tab");
		const QString skillsTab = french ? QStringLiteral("Onglet Compétences") : QStringLiteral("Skills Tab");
		const QString itemsTab = french ? QStringLiteral("Onglet Objets") : QStringLiteral("Items Tab");
		const QString conditionsTab = french ? QStringLiteral("Onglet Conditions") : QStringLiteral("Conditions Tab");
		const QString systemTab = french ? QStringLiteral("Onglet Système") : QStringLiteral("System Tab");
		const QString battleAnimationsTab = french ? QStringLiteral("Onglet Animations de combat") : QStringLiteral("Battle Animations Tab");
		const QString globalAnimationsTab = french ? QStringLiteral("Onglet Animations globales") : QStringLiteral("Global Animations Tab");
		const QString monsterAnimationsTab = french ? QStringLiteral("Animations de monstres") : QStringLiteral("Monster Animations");
		const QString stringsTab = french ? QStringLiteral("Onglet Chaînes") : QStringLiteral("Strings Tab");
		if (dialog.windowTitle() != databaseTitle || dialog.bTilesets->text() != tilesetsButton
			|| dialog.wTilesets->label_4->text() != tilesetsTab || dialog.wCharacters->windowTitle() != charactersTab
			|| dialog.wCharacterSprites->windowTitle() != characterSpritesTab || dialog.wSkills->windowTitle() != skillsTab
			|| dialog.wItems->windowTitle() != itemsTab || dialog.wConditions->windowTitle() != conditionsTab
			|| dialog.wSystem->windowTitle() != systemTab || dialog.wBattleAnimations->windowTitle() != battleAnimationsTab
			|| dialog.wGlobalAnimations->windowTitle() != globalAnimationsTab
			|| dialog.wMonsterAnimations->windowTitle() != monsterAnimationsTab || dialog.wStrings->windowTitle() != stringsTab)
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing loading dialog";
	{
		Loading dialog(QStringLiteral("Loading Project"));
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Chargement du projet") : QStringLiteral("Loading Project");
		const QString expectedLoading = french ? QStringLiteral("Chargement") : QStringLiteral("Loading");
		if (dialog.windowTitle() != expectedTitle || dialog.lblTitle->text() != expectedTitle
			|| dialog.lblLoading->text() != expectedLoading)
			return 1;
		dialog.doneLoading();
	}
	qInfo() << "Testing create project";
	{
		CreateProject dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Créer un projet") : QStringLiteral("Create Project");
		if (dialog.windowTitle() != expectedTitle)
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing open project";
	{
		OpenProject dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Ouvrir un projet") : QStringLiteral("Open Project");
		if (dialog.windowTitle() != expectedTitle)
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing event and variable dialogs";
	{
		BrowseMapEvents dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Parcourir les événements de la carte") : QStringLiteral("Browse Map Events");
		const QString displayMessage = french ? QStringLiteral("Affichage du message") : QStringLiteral("Display Message");
		if (dialog.windowTitle() != expectedTitle || dialog.bDisplayMessage->text() != displayMessage
			|| dialog.bVariables->text() != QStringLiteral("Variables"))
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	{
		MapProperties dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Propriétés de la carte") : QStringLiteral("Map Properties");
		if (dialog.windowTitle() != expectedTitle || dialog.lblName->text() != (french ? QStringLiteral("Nom") : QStringLiteral("Name"))
			|| dialog.lblDimensions->text() != QStringLiteral("Dimensions"))
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	{
		ConfigureEvent_DisplayMessage dialog;
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Affichage du message") : QStringLiteral("Display Message");
		if (dialog.windowTitle() != expectedTitle)
			return 1;
		dialog.setColor(QColor(Qt::red), QColor(Qt::blue));
		QApplication::processEvents();
		if (dialog.getTopColor() != QColor(Qt::red) || dialog.getBottomColor() != QColor(Qt::blue))
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	{
		VariableSelector dialog(VariableSelector::TYPE_NUMBERS, 0);
		if (dialog.windowTitle() != QStringLiteral("Variables") || dialog.lblVariables->text() != QStringLiteral("Variables"))
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	{
		VariableSelector dialog(VariableSelector::TYPE_SWITCHES, 0);
		const bool french = Localization::language() == "fr";
		const QString expectedTitle = french ? QStringLiteral("Interrupteurs") : QStringLiteral("Switches");
		if (dialog.windowTitle() != expectedTitle || dialog.lblVariables->text() != expectedTitle)
			return 1;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "UI smoke tests passed";
	return 0;
}
