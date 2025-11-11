#include <QCoreApplication>
#include <QDirIterator>
#include <QtDebug>

#include <ctkPluginFrameworkFactory.h>
#include <ctkPluginFramework.h>
#include <ctkPluginException.h>
#include <ctkPluginContext.h>

#include "login_service.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    ctkPluginFrameworkFactory frameWorkFactory;
    QSharedPointer<ctkPluginFramework> framework = frameWorkFactory.getFramework();
    try {
        framework->init();
        framework->start();
        qDebug() << "CTK Plugin Framework start ...";
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to initialize the plugin framework: " << e.what();
        return -1;
    }

    ctkPluginContext* pluginContext = framework->getPluginContext();


    QString path = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + "/user_packages/");
    qDebug() << "plugin path is " << path;
    if (!QDir(path).exists()) {
        qDebug() << "Plugin path does not exist:" << path;
    }

    try {
        QString PluginA_dir = QDir::toNativeSeparators(path + "liborg_mydomain_log.dll");
        QSharedPointer<ctkPlugin> plugin = pluginContext->installPlugin(QUrl::fromLocalFile(PluginA_dir));
        qDebug() << QString("Plugin[%1_%2] installed...").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());

        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1_%2] started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
    } catch (const ctkPluginException &e) {
        qDebug() << QString("Failed install or run plugin: ") << e.what();
        return -2;
    }

    try{
        QString PluginA_dir = QDir::toNativeSeparators(path + "liborg_mydomain_login.dll");
        QSharedPointer<ctkPlugin> plugin = pluginContext->installPlugin(QUrl::fromLocalFile(PluginA_dir));
        qDebug() << QString("Plugin[%1_%2] installed...").arg(plugin->getSymbolicName()).arg(
            plugin->getVersion().toString());

        plugin->start(ctkPlugin::START_TRANSIENT);
        qDebug() << QString("Plugin[%1_%2] started").arg(plugin->getSymbolicName()).
                                                     arg(plugin->getVersion().toString());
    }
    catch (const ctkPluginException& e){
        qDebug() << QString("Failed install or run plugin: ") << e.what();
        return -2;
    }

    // 获取服务引用
    ctkServiceReference reference = pluginContext->getServiceReference<LoginService>();
    if (reference) {
        // 获取指定 ctkServiceReference 引用的服务对象
        LoginService* service = qobject_cast<LoginService *>(pluginContext->getService(reference));
        if (service != Q_NULLPTR) {
            // 调用服务
            service->login("root", "123456");
        }
    }

    return app.exec();
}
