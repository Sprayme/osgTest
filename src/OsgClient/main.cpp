#include <glut.h>
#include <osg/Geode>
#include <osg/Object>
#include <osgUtil/SmoothingVisitor>
#include <osg/ShapeDrawable>


#include <osg/Group>
#include <osgDB/ReadFile>
#include <osgViewer/Viewer>
int main(int argc, char* argv[])
{
    osg::ref_ptr<osg::Node> model1 = osgDB::readNodeFile("cow.osg");
    osg::ref_ptr<osg::Node> model2 = osgDB::readNodeFile("D:/osg/osgHub/build_x64/src/OsgClient/Debug/cessna.osg");

    osg::ref_ptr<osg::Group> root = new osg::Group;
    root->addChild(model1);
    root->addChild(model2);

    osgViewer::Viewer viewer;
    viewer.setSceneData(root.get());


    // right window + right slave camera
    {
        osg::ref_ptr<osg::GraphicsContext::Traits> traits = new osg::GraphicsContext::Traits;
        traits->x = 0;
        traits->y =  0;
        traits->width = 600;
        traits->height = 480;
        traits->windowDecoration = true;
        traits->doubleBuffer = true;
        traits->sharedContext = 0;
        traits->readDISPLAY();
        traits->setUndefinedScreenDetailsToDefaultScreen();

        osg::ref_ptr<osg::GraphicsContext> gc = osg::GraphicsContext::createGraphicsContext(traits.get());

        osg::ref_ptr<osg::Camera> camera = new osg::Camera;
        camera->setGraphicsContext(gc.get());
        camera->setViewport(new osg::Viewport(0, 0, traits->width, traits->height));
        GLenum buffer = traits->doubleBuffer ? GL_BACK : GL_FRONT;
        camera->setDrawBuffer(buffer);
        camera->setReadBuffer(buffer);

        // add this slave camera to the viewer, with a shift right of the projection matrix
        viewer.addSlave(camera.get(), osg::Matrixd::translate(0.0, 0.0, 0.0), osg::Matrixd());
    }
    return viewer.run();
}