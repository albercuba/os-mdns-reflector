<?php

namespace OPNsense\MDNSReflector\Api;

use OPNsense\Base\ApiMutableServiceControllerBase;
use OPNsense\Core\Backend;
use OPNsense\MDNSReflector\MDNSReflector;

class ServiceController extends ApiMutableServiceControllerBase
{
    protected static $internalServiceClass = '\\OPNsense\\MDNSReflector\\MDNSReflector';
    protected static $internalServiceTemplate = 'OPNsense/MDNSReflector';
    protected static $internalServiceEnabled = 'enabled';
    protected static $internalServiceName = 'mdnsreflector';

    private function serviceCanRun(MDNSReflector $mdl)
    {
        $interfaces = array_values(array_filter(explode(',', (string)$mdl->interfaces)));
        return (string)$mdl->enabled === '1' && count($interfaces) >= 2;
    }

    public function reconfigureAction()
    {
        if (!$this->request->isPost()) {
            return ['status' => 'failed'];
        }

        $mdl = new MDNSReflector();
        $backend = new Backend();

        $this->stopAction();
        $backend->configdRun('template reload OPNsense/MDNSReflector');

        if ($this->serviceCanRun($mdl)) {
            $this->startAction();
        }

        $backend->configdRun('filter reload');

        return ['status' => 'ok'];
    }
}
