#include <glut.h>
#include <osg/Geode>
#include <osg/Object>
#include <osg/CopyOp>
#include <osgUtil/Simplifier>
#include <osgUtil/CullVisitor>
#include <osgUtil/SmoothingVisitor>
#include <osg/ShapeDrawable>

#include <osgDB/ReadFile>
#include <osgDB/FileUtils>

#include <osg/Group>
#include <osgDB/ReadFile>
#include <osgViewer/Viewer>
#include <osg/MatrixTransform>

#include<osg/ProxyNode>
#include<osg/PagedLOD>


//添加一个可以自动切换状态的绘制类

class AnimateSwitch :public osg::Switch 
{
public:
    AnimateSwitch() :osg::Switch(), m_iCount(0)
    {
        
    }
    AnimateSwitch(const AnimateSwitch& copy, const osg::CopyOp::Options& op = osg::CopyOp::Options::SHALLOW_COPY)
        :osg::Switch(copy, op), m_iCount(copy.m_iCount)
    {
    
    }

    //META_Node(osg, AnimatingSwitch);

    virtual void traverse(osg::NodeVisitor& nv)
    {
        //可以是刷新率
        //更新的时间与每分钟的刷新率相关
//traverse()方法被广泛重新实现来扩展不同的节点类型，他涉及到为实际使用读取变换矩阵与渲染状态的机制。
//输入的参数 osg::NodeVisito& 是各种节点操作的关键。他白哦是访问节点的便利类型，例如更新，事件与裁剪遍历。
//裁剪遍历是osgUtil::CullVisitor, 可以使用下面的代码片段由osg::Visitor&参数获取
//osgUtil::CullVisitor* cv = dynamic_cast<osgUtil::CullVisitor*>(&nv);

        if (!((++m_iCount) % 120))
        {
            std::cout << __FUNCTION__ << __LINE__ << std::endl;
            setValue(0, !getValue(0));
            setValue(1, !getValue(1));
        }
        osg::Switch::traverse(nv);
    }

    ~AnimateSwitch()
    {
    
    }

    int m_iCount;
};

int main(int argc, char* argv[])
{

    //1.加载对应的plugins库文件
    // 打印当前工作目录
    std::string strWorkDir = osgDB::getCurrentWorkingDirectory();

    //设置目录
    osgDB::setDataFilePathList("D:\\osg\\osgTest\\res\\OpenSceneGraph-Data-master");

    ////通过代理节点载入模型
    //osg::ref_ptr<osg::ProxyNode> cessna1 = new osg::ProxyNode;
    //cessna1->setFileName(0, "cessna.osg");

    //osg::ref_ptr<osg::ProxyNode> cessna2 = new osg::ProxyNode;
    //cessna2->setFileName(0, "cessna.osg");

    osg::ref_ptr<osg::Node> cessna1 = new osg::Node;
    cessna1 = osgDB::readNodeFile("cessna.osg");

    osg::ref_ptr<osg::Node> cessna2 = new osg::Node;
    cessna2 = osgDB::readNodeFile("cessnafire.osg");

    osg::ref_ptr<AnimateSwitch> root = new AnimateSwitch;
    root->addChild(cessna1, true);
    root->addChild(cessna2, false);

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