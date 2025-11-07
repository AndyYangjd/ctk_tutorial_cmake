#include <QApplication>
#include <QPushButton>
#include <QDebug>
#include <QCoreApplication>
#include <QDirIterator>
#include <QStandardPaths>

#include "ctkPluginFramework.h"
#include "ctkPluginFrameworkFactory.h"
#include "ctkPluginException.h"
#include <ctkPluginContext.h>

#include "hello_service.h"


int main(int argc, char* argv[]){
    // Helpful diagnostics
    qputenv("CTK_PLUGINFW_DEBUG", "1");
    qputenv("CTK_PLUGINFW_LOG_CONSOLE", "1");

    QCoreApplication app(argc, argv);
    app.setApplicationName("hello-ctk");
    app.setOrganizationDomain("example.com");
    app.setApplicationName("hello-ctk");

    // Framework properties
    ctkProperties props;

    const QString storageDir =  QDir::toNativeSeparators(
        QCoreApplication::applicationDirPath() + "/ctk-pluginfw");
    QDir().mkpath(storageDir);
    props.insert("org.commontk.pluginfw.storage.dir", storageDir);

    props.insert("org.commontk.pluginfw.storage.cleanOnFirstInit", true);

    QString pluginDir = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + "/user_packages/");
    qDebug() << "pluginDir is " << pluginDir;
    props.insert("org.commontk.pluginfw.plugins.dir", pluginDir);

    props.insert("org.commontk.pluginfw.debug", true);
    props.insert("org.commontk.pluginfw.log.level", 4);

    ctkPluginFrameworkFactory frameWorkFactory(props);
    QSharedPointer<ctkPluginFramework> framework = frameWorkFactory.getFramework();
    try {
        framework->init();
        framework->start();
        qDebug() << "CTK Plugin Framework start ...";
    } catch (const ctkPluginException &e) {
        qDebug() << "Failed to initialize/start the plugin framework:" << e.what();
        qDebug() << "message:" << e.message() << "type:" << e.getType();
        return -1;
    }

    // get plugin context
    ctkPluginContext* context = framework->getPluginContext();

    // get plugin folder
    QString path = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + "/user_packages/");
    qDebug() << "plugin path is " << path;
    if (!QDir(path).exists()) {
        qDebug() << "Plugin path does not exist:" << path;
    }

    // install all plugin in plugin-dir
    QDirIterator itPlugin(path, QStringList() << "*.dll", QDir::Files);
    while (itPlugin.hasNext()) {
        QString strPlugin = itPlugin.next();
        try {
            // install plugin
            QSharedPointer<ctkPlugin> plugin = context->installPlugin(QUrl::fromLocalFile(strPlugin));
            qDebug() << QString("Plugin[%1-V%2] is installed").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
            // start plugin
            plugin->start(ctkPlugin::START_TRANSIENT);
            qDebug() << QString("Plugin[%1-V%2] is started").arg(plugin->getSymbolicName()).arg(plugin->getVersion().toString());
        } catch (const ctkPluginException &e) {
            qDebug() << "Failed to install plugin " << QUrl::fromLocalFile(strPlugin) << ", " << e.what() << ", type is " << e.getType() << ", msg is " << e.message();
            continue;
        }
    }

    // get service reference
    ctkServiceReference reference = context->getServiceReference<HelloService>();
    if (reference) {
        HelloService* service = qobject_cast<HelloService *>(context->getService(reference));
        if (service != Q_NULLPTR) {
            // call service
            service->sayHello();
        }
    }else{
        qDebug() << "Failed to get service reference for HelloService";
    }

    return app.exec();
}