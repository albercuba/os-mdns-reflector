<script>
$(document).ready(function() {
    mapDataToFormUI({'frm_GeneralSettings': "/api/mdnsreflector/settings/get"}).done(function() {
        $('.selectpicker').selectpicker('refresh');
        updateServiceControlUI('mdnsreflector');
    });

    $("#reconfigureAct").SimpleActionButton({
        onPreAction: function() {
            const dfObj = $.Deferred();
            saveFormToEndpoint("/api/mdnsreflector/settings/set", 'frm_GeneralSettings', dfObj.resolve, true, dfObj.reject);
            return dfObj;
        },
        onAction: function(data, status) {
            if (status === "success" && data.result === 'saved') {
                ajaxCall("/api/mdnsreflector/service/reconfigure", {}, function(reconfigData, reconfigStatus) {
                    if (reconfigStatus === "success" && reconfigData.status === 'ok') {
                        updateServiceControlUI('mdnsreflector');
                    }
                });
            }
        }
    });

    updateServiceControlUI('mdnsreflector');
});
</script>

<section class="page-content-main">
    <div class="content-box">
        {{ partial("layout_partials/base_form", ['fields': general, 'id': 'frm_GeneralSettings']) }}
    </div>
    <br/>
    <div class="content-box">
        <div class="col-md-12">
            <br/>
            <button class="btn btn-primary" id="reconfigureAct"
                    data-endpoint="/api/mdnsreflector/service/reconfigure"
                    data-label="{{ lang._('Apply') }}"
                    type="button">
                {{ lang._('Apply') }}
            </button>
            <br/><br/>
        </div>
    </div>
</section>
