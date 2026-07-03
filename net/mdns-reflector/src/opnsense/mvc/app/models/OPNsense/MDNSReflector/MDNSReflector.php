<?php

/*
 * Copyright (C) 2026
 * All rights reserved.
 */

namespace OPNsense\MDNSReflector;

use OPNsense\Base\BaseModel;
use OPNsense\Base\Messages\Message;

class MDNSReflector extends BaseModel
{
    public function performValidation($validateFullModel = false)
    {
        $messages = parent::performValidation($validateFullModel);

        if ($validateFullModel || $this->enabled->isFieldChanged() || $this->interfaces->isFieldChanged()) {
            if ((string)$this->enabled === '1') {
                $interfaces = array_values(array_filter(explode(',', (string)$this->interfaces)));
                if (count($interfaces) < 2) {
                    $messages->appendMessage(new Message(
                        gettext('At least two interfaces must be selected when the reflector is enabled.'),
                        $this->interfaces->getInternalXMLTagName()
                    ));
                }
            }
        }

        return $messages;
    }
}
