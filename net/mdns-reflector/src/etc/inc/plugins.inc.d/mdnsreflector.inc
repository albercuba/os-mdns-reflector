<?php

use OPNsense\Firewall\Plugin;

function mdnsreflector_services()
{
    global $config;

    $services = [];

    if (
        isset($config['OPNsense']['MDNSReflector']['enabled']) &&
        $config['OPNsense']['MDNSReflector']['enabled'] == '1'
    ) {
        $services[] = [
            'description' => gettext('mDNS Reflector'),
            'configd' => [
                'start' => ['mdnsreflector start'],
                'restart' => ['mdnsreflector restart'],
                'stop' => ['mdnsreflector stop'],
            ],
            'name' => 'mdns-reflector',
        ];
    }

    return $services;
}

function mdnsreflector_xmlrpc_sync()
{
    return [[
        'description' => gettext('mDNS Reflector'),
        'section' => 'OPNsense.MDNSReflector',
        'id' => 'mdns-reflector',
        'services' => ['mdns-reflector'],
    ]];
}

function mdnsreflector_selected_interfaces()
{
    $model = new \OPNsense\MDNSReflector\MDNSReflector();
    $interfaces = array_values(array_filter(explode(',', (string)$model->interfaces)));
    return array_values(array_unique($interfaces));
}

function mdnsreflector_interface_has_ipv6(Plugin $fw, $interface)
{
    foreach ($fw->getInterfaceMapping() as $ifname => $payload) {
        if ($ifname !== $interface) {
            continue;
        }
        return !empty($payload['ifconfig']['ipv6']);
    }

    return false;
}

function mdnsreflector_firewall(Plugin $fw)
{
    global $config;

    $model = new \OPNsense\MDNSReflector\MDNSReflector();
    if ((string)$model->enabled !== '1' || (string)$model->auto_firewall_rules !== '1') {
        return;
    }

    $interfaces = mdnsreflector_selected_interfaces();
    if (count($interfaces) < 2) {
        return;
    }

    $defaults = [
        'type' => 'pass',
        'protocol' => 'udp',
        'statetype' => 'keep',
        'quick' => true,
        'disablereplyto' => 1,
        'log' => !isset($config['syslog']['nologdefaultpass']),
        '#ref' => 'ui/mdnsreflector',
    ];

    foreach ($interfaces as $interface) {
        $fw->registerFilterRule(
            400000,
            [
                'interface' => $interface,
                'direction' => 'in',
                'ipprotocol' => 'inet',
                'source' => ['network' => $interface],
                'destination' => [
                    'address' => '224.0.0.251',
                    'port' => '5353',
                ],
                'descr' => 'Auto rule: mdns-reflector mDNS',
            ],
            $defaults
        );

        if (mdnsreflector_interface_has_ipv6($fw, $interface)) {
            $fw->registerFilterRule(
                400000,
                [
                    'interface' => $interface,
                    'direction' => 'in',
                    'ipprotocol' => 'inet6',
                    'source' => ['network' => $interface],
                    'destination' => [
                        'address' => 'ff02::fb',
                        'port' => '5353',
                    ],
                    'descr' => 'Auto rule: mdns-reflector mDNS IPv6',
                ],
                $defaults
            );
        }
    }
}
