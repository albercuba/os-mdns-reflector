<?php

namespace OPNsense\MDNSReflector;

class IndexController extends \OPNsense\Base\IndexController
{
    public function indexAction()
    {
        $this->view->general = $this->getForm('general');
        $this->view->pick('OPNsense/MDNSReflector/index');
    }
}
