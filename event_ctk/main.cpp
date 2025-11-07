#include <QCoreApplication>
#include <QDirIterator>
#include <QtDebug>

#include "ctkPluginFrameworkFactory.h"
#include "ctkPluginFramework.h"
#include "ctkPluginFrameworkLauncher.h"
#include "ctkPluginContext.h"
#include "ctkPluginException.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // add path in the search path
    // ctkPluginFrameworkLauncher::addSearchPath(QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + "/plugins"));
    // start the framework
    ctkPluginFrameworkLauncher::start("org.commontk.eventadmin");

    // ctkPluginFrameworkFactory frameworkFactory;
    // QSharedPointer<ctkPluginFramework> framework = frameworkFactory.getFramework();

    // try {
    //     framework->init();
    //     framework->start();
    //     qDebug() << "======================================";
    //     qDebug() << "CTK plugin framework start...";
    //     qDebug() << "======================================";
    // } catch (const ctkPluginException &e) {
    //     qDebug() << "CTK plugin framework init err: " << e.what();
    //     return -1;
    // }

    ctkPluginContext* context = ctkPluginFrameworkLauncher::getPluginContext();

    QString path = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + "/user_packages");

    try {
        QSharedPointer<ctkPlugin> plugin = context->installPlugin(QUrl::fromLocalFile(path + "/liborg_mydomain_blogeventhandler.dll"));
        qDebug() << QString("Plugin[%1-V%2] is installed...").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1-V%2] started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to start BlogEventHandler" << e.what();
        return -2;
    }

    try {
        QSharedPointer<ctkPlugin> plugin = context->installPlugin(QUrl::fromLocalFile(path + "/liborg_mydomain_blogeventhandlerusingslots.dll"));
        qDebug() << QString("Plugin[%1-V%2] is installed...").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1-V%2] started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to start BlogEventHandler" << e.what();
        return -2;
    }

    try {
        QSharedPointer<ctkPlugin> plugin = context->installPlugin(QUrl::fromLocalFile(path + "/liborg_mydomain_blogmanager.dll"));
        qDebug() << QString("Plugin[%1-V%2] is installed...").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1-V%2] started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to start BlogManager" << e.what();
        return -2;
    }

    try {
        QSharedPointer<ctkPlugin> plugin = context->installPlugin(QUrl::fromLocalFile(path + "/liborg_mydomain_blogmanagerusingsignals.dll"));
        qDebug() << QString("Plugin[%1-V%2] is installed...").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1-V%2] started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to start BlogManager" << e.what();
        return -2;
    }

    // 停止插件
    // ctkPluginFrameworkLauncher::stop();

    return app.exec();
}
