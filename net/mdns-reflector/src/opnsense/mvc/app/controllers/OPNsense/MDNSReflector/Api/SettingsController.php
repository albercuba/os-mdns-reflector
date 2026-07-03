<?php

namespace OPNsense\MDNSReflector\Api;

use OPNsense\Base\ApiMutableModelControllerBase;

class SettingsController extends ApiMutableModelControllerBase
{
    protected static $internalModelClass = '\\OPNsense\\MDNSReflector\\MDNSReflector';
    protected static $internalModelName = 'mdnsreflector';
}
